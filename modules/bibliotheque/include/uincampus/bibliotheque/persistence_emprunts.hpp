#pragma once

#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <stdexcept>
#include <string>

#include <nlohmann/json.hpp>

#include "uincampus/bibliotheque/emprunt.hpp"
#include "uincampus/erreurs.hpp"
#include "uincampus/bibliotheque/bibliotheque.hpp"
#include "uincampus/bibliotheque/service_emprunts.hpp"

namespace uin::bibliotheque {

// Persistance JSON versionnee des emprunts, sur le modele du socle :
//  - sauvegarde atomique : on ecrit dans un fichier temporaire, puis on renomme,
//    un echec ne detruit jamais le fichier precedent (EF-C04)
//  - chargement tout-ou-rien : la moindre donnee invalide refuse tout le fichier,
//    avec le nom du fichier et la cause (EF-C03)
inline constexpr int versionFormatEmprunts = 1;

[[nodiscard]] inline std::string dateEnTexte(Date date) {
    return std::format("{:04}-{:02}-{:02}",
                       static_cast<int>(date.year()),
                       static_cast<unsigned>(date.month()),
                       static_cast<unsigned>(date.day()));
}

[[nodiscard]] inline Date dateDepuisTexte(const std::string& texte,
                                          const std::string& fichier) {
    try {
        if (texte.size() != 10 || texte[4] != '-' || texte[7] != '-') {
            throw FormatInvalide{"format attendu AAAA-MM-JJ"};
        }
        Date date{std::chrono::year{std::stoi(texte.substr(0, 4))},
                  std::chrono::month{static_cast<unsigned>(std::stoi(texte.substr(5, 2)))},
                  std::chrono::day{static_cast<unsigned>(std::stoi(texte.substr(8, 2)))}};
        if (!date.ok()) {
            throw FormatInvalide{"date inexistante"};
        }
        return date;
    } catch (const std::exception&) {
        throw FormatInvalide{fichier + " : date invalide '" + texte + "'"};
    }
}

inline void sauvegarderEmprunts(const ServiceEmprunts& service,
                                const std::filesystem::path& chemin) {
    nlohmann::json racine;
    racine["version"] = versionFormatEmprunts;
    racine["emprunts"] = nlohmann::json::array();
    for (const Emprunt& e : service.emprunts()) {
        nlohmann::json objet;
        objet["exemplaire"] = e.numeroExemplaire().valeur();
        objet["matricule"] = e.matricule();
        objet["date_emprunt"] = dateEnTexte(e.dateEmprunt());
        objet["date_retour_prevue"] = dateEnTexte(e.dateRetourPrevue());
        if (e.dateRetourReel().has_value()) {
            objet["date_retour_reel"] = dateEnTexte(e.dateRetourReel().value());
        } else {
            objet["date_retour_reel"] = nullptr;
        }
        racine["emprunts"].push_back(objet);
    }

    std::filesystem::path temporaire = chemin;
    temporaire += ".tmp";
    {
        std::ofstream sortie{temporaire};
        if (!sortie) {
            throw ErreurFichier{"impossible d'ecrire " + temporaire.string()};
        }
        sortie << racine.dump(2) << '\n';
        if (!sortie) {
            throw ErreurFichier{"echec d'ecriture dans " + temporaire.string()};
        }
    }
    std::filesystem::rename(temporaire, chemin);
}

[[nodiscard]] inline ServiceEmprunts chargerEmprunts(const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    if (!entree) {
        throw ErreurFichier{"fichier introuvable : " + chemin.string()};
    }
    nlohmann::json racine;
    try {
        entree >> racine;
    } catch (const std::exception& e) {
        throw FormatInvalide{chemin.string() + " : JSON invalide, " + e.what()};
    }
    if (!racine.contains("version") || racine["version"].get<int>() != versionFormatEmprunts) {
        throw FormatInvalide{chemin.string() + " : version de format non prise en charge"};
    }
    if (!racine.contains("emprunts") || !racine["emprunts"].is_array()) {
        throw FormatInvalide{chemin.string() + " : champ 'emprunts' absent ou invalide"};
    }

    ServiceEmprunts service;
    for (const auto& objet : racine["emprunts"]) {
        try {
            std::optional<Date> retourReel;
            if (!objet["date_retour_reel"].is_null()) {
                retourReel = dateDepuisTexte(objet["date_retour_reel"].get<std::string>(),
                                             chemin.string());
            }
            service.restaurer(Emprunt::restaurer(
                NumeroExemplaire{objet["exemplaire"].get<std::string>()},
                objet["matricule"].get<std::string>(),
                dateDepuisTexte(objet["date_emprunt"].get<std::string>(), chemin.string()),
                dateDepuisTexte(objet["date_retour_prevue"].get<std::string>(), chemin.string()),
                retourReel));
        } catch (const std::runtime_error&) {
            throw;
        } catch (const std::exception& e) {
            throw FormatInvalide{chemin.string() + " : emprunt invalide, " + e.what()};
        }
    }
    return service;
}


// Version 2 du format : le catalogue (ouvrages, exemplaires) est
// sauvegarde avec les emprunts (EF-C02). La version 1, qui ne
// contenait que les emprunts, reste lisible : catalogue vide.
inline constexpr int versionFormatBibliotheque = 2;

inline void sauvegarderBibliotheque(const Bibliotheque& bibliotheque,
                                    const std::filesystem::path& chemin) {
    nlohmann::json racine;
    racine["version"] = versionFormatBibliotheque;
    racine["ouvrages"] = nlohmann::json::array();
    for (const Ouvrage& o : bibliotheque.catalogue().ouvrages()) {
        racine["ouvrages"].push_back({{"isbn", o.isbn()},
                                      {"titre", o.titre()},
                                      {"auteur", o.auteur()},
                                      {"annee", o.annee()}});
    }
    racine["exemplaires"] = nlohmann::json::array();
    for (const Exemplaire& e : bibliotheque.catalogue().exemplaires()) {
        racine["exemplaires"].push_back(
            {{"numero", e.numero.valeur()}, {"isbn", e.isbn}});
    }
    racine["emprunts"] = nlohmann::json::array();
    for (const Emprunt& e : bibliotheque.emprunts().emprunts()) {
        nlohmann::json objet;
        objet["exemplaire"] = e.numeroExemplaire().valeur();
        objet["matricule"] = e.matricule();
        objet["date_emprunt"] = dateEnTexte(e.dateEmprunt());
        objet["date_retour_prevue"] = dateEnTexte(e.dateRetourPrevue());
        if (e.dateRetourReel().has_value()) {
            objet["date_retour_reel"] =
                dateEnTexte(e.dateRetourReel().value());
        } else {
            objet["date_retour_reel"] = nullptr;
        }
        racine["emprunts"].push_back(objet);
    }

    std::filesystem::path temporaire = chemin;
    temporaire += ".tmp";
    {
        std::ofstream sortie{temporaire};
        if (!sortie) {
            throw ErreurFichier{"impossible d'ecrire " + temporaire.string()};
        }
        sortie << racine.dump(2) << char(10);
        if (!sortie) {
            throw ErreurFichier{"echec d'ecriture dans " + temporaire.string()};
        }
    }
    std::filesystem::rename(temporaire, chemin);
}

[[nodiscard]] inline Bibliotheque chargerBibliotheque(
    const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    if (!entree) {
        throw ErreurFichier{"fichier introuvable : " + chemin.string()};
    }
    nlohmann::json racine;
    try {
        entree >> racine;
    } catch (const std::exception& e) {
        throw FormatInvalide{chemin.string() + " : JSON invalide, " + e.what()};
    }
    const int version = racine.value("version", 0);
    if (version != versionFormatEmprunts &&
        version != versionFormatBibliotheque) {
        throw FormatInvalide{chemin.string() +
                             " : version de format non prise en charge"};
    }
    if (!racine.contains("emprunts") || !racine["emprunts"].is_array()) {
        throw FormatInvalide{chemin.string() +
                             " : champ 'emprunts' absent ou invalide"};
    }

    Bibliotheque bibliotheque;
    if (version == versionFormatBibliotheque) {
        if (!racine.contains("ouvrages") || !racine["ouvrages"].is_array() ||
            !racine.contains("exemplaires") ||
            !racine["exemplaires"].is_array()) {
            throw FormatInvalide{chemin.string() +
                                 " : catalogue absent ou invalide"};
        }
        try {
            for (const auto& objet : racine["ouvrages"]) {
                bibliotheque.ajouterOuvrage(Ouvrage{
                    objet["isbn"].get<std::string>(),
                    objet["titre"].get<std::string>(),
                    objet["auteur"].get<std::string>(),
                    objet["annee"].get<int>()});
            }
            for (const auto& objet : racine["exemplaires"]) {
                bibliotheque.ajouterExemplaire(
                    NumeroExemplaire{objet["numero"].get<std::string>()},
                    objet["isbn"].get<std::string>());
            }
        } catch (const std::exception& e) {
            throw FormatInvalide{chemin.string() + " : catalogue invalide, " +
                                 e.what()};
        }
    }

    ServiceEmprunts service;
    for (const auto& objet : racine["emprunts"]) {
        try {
            std::optional<Date> retourReel;
            if (!objet["date_retour_reel"].is_null()) {
                retourReel = dateDepuisTexte(
                    objet["date_retour_reel"].get<std::string>(),
                    chemin.string());
            }
            service.restaurer(Emprunt::restaurer(
                NumeroExemplaire{objet["exemplaire"].get<std::string>()},
                objet["matricule"].get<std::string>(),
                dateDepuisTexte(objet["date_emprunt"].get<std::string>(),
                                chemin.string()),
                dateDepuisTexte(objet["date_retour_prevue"].get<std::string>(),
                                chemin.string()),
                retourReel));
        } catch (const std::runtime_error&) {
            throw;
        } catch (const std::exception& e) {
            throw FormatInvalide{chemin.string() + " : emprunt invalide, " +
                                 e.what()};
        }
    }
    // Coherence (EF-C03) : un emprunt ne peut viser qu'un exemplaire
    // du catalogue, quand le fichier en contient un.
    if (!bibliotheque.catalogue().ouvrages().empty()) {
        for (const Emprunt& e : service.emprunts()) {
            if (!bibliotheque.catalogue().contientExemplaire(
                    e.numeroExemplaire())) {
                throw FormatInvalide{chemin.string() +
                                     " : emprunt d'un exemplaire absent du "
                                     "catalogue : " +
                                     e.numeroExemplaire().valeur()};
            }
        }
    }
    bibliotheque.restaurerEmprunts(std::move(service));
    return bibliotheque;
}

} // namespace uin::bibliotheque
