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
            throw std::invalid_argument{"format attendu AAAA-MM-JJ"};
        }
        Date date{std::chrono::year{std::stoi(texte.substr(0, 4))},
                  std::chrono::month{static_cast<unsigned>(std::stoi(texte.substr(5, 2)))},
                  std::chrono::day{static_cast<unsigned>(std::stoi(texte.substr(8, 2)))}};
        if (!date.ok()) {
            throw std::invalid_argument{"date inexistante"};
        }
        return date;
    } catch (const std::exception&) {
        throw std::runtime_error{fichier + " : date invalide '" + texte + "'"};
    }
}

inline void sauvegarderEmprunts(const ServiceEmprunts& service,
                                const std::filesystem::path& chemin) {
    nlohmann::json racine;
    racine["version"] = versionFormatEmprunts;
    racine["emprunts"] = nlohmann::json::array();
    for (const Emprunt& e : service.emprunts()) {
        nlohmann::json objet;
        objet["exemplaire"] = e.numeroExemplaire();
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
            throw std::runtime_error{"impossible d'ecrire " + temporaire.string()};
        }
        sortie << racine.dump(2) << '\n';
        if (!sortie) {
            throw std::runtime_error{"echec d'ecriture dans " + temporaire.string()};
        }
    }
    std::filesystem::rename(temporaire, chemin);
}

[[nodiscard]] inline ServiceEmprunts chargerEmprunts(const std::filesystem::path& chemin) {
    std::ifstream entree{chemin};
    if (!entree) {
        throw std::runtime_error{"fichier introuvable : " + chemin.string()};
    }
    nlohmann::json racine;
    try {
        entree >> racine;
    } catch (const std::exception& e) {
        throw std::runtime_error{chemin.string() + " : JSON invalide, " + e.what()};
    }
    if (!racine.contains("version") || racine["version"].get<int>() != versionFormatEmprunts) {
        throw std::runtime_error{chemin.string() + " : version de format non prise en charge"};
    }
    if (!racine.contains("emprunts") || !racine["emprunts"].is_array()) {
        throw std::runtime_error{chemin.string() + " : champ 'emprunts' absent ou invalide"};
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
                objet["exemplaire"].get<std::string>(),
                objet["matricule"].get<std::string>(),
                dateDepuisTexte(objet["date_emprunt"].get<std::string>(), chemin.string()),
                dateDepuisTexte(objet["date_retour_prevue"].get<std::string>(), chemin.string()),
                retourReel));
        } catch (const std::runtime_error&) {
            throw;
        } catch (const std::exception& e) {
            throw std::runtime_error{chemin.string() + " : emprunt invalide, " + e.what()};
        }
    }
    return service;
}

} // namespace uin::bibliotheque
