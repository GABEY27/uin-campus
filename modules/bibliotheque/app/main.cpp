// Application uin-bibliotheque - Sujet 1, partie emprunts.
// EF-C01 : charge les usagers du socle (--campus, defaut donnees.json)
// EF-C02 : charge et sauvegarde les emprunts (--donnees, defaut emprunts.json)
// EF-C05 : menu interactif, saisie invalide redemandee par uin::lireEntier
// EF-C06 : export CSV des emprunts, separateur ';', BOM pour Excel
// EF-C09 : rapport des retards affiche a l'ecran
// EF-C10 : --aide, --version, codes de retour 0, 1, 2

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "uincampus/bibliotheque/persistence_emprunts.hpp"
#include "uincampus/bibliotheque/usagers.hpp"
#include "uincampus/erreurs.hpp"
#include "uincampus/persistence.hpp"
#include "uincampus/saisie.hpp"

namespace {

using namespace uin::bibliotheque;

Date aujourdHui() {
    const auto jours = std::chrono::floor<std::chrono::days>(
        std::chrono::system_clock::now());
    return Date{std::chrono::sys_days{jours}};
}

// Date tapee au format AAAA-MM-JJ, ou vide pour aujourd'hui.
Date lireDate(const std::string& invite) {
    while (true) {
        const std::string texte =
            uin::lireTexte(invite + " (AAAA-MM-JJ, vide = aujourd'hui) : ");
        if (texte.empty()) {
            return aujourdHui();
        }
        try {
            return dateDepuisTexte(texte, "saisie");
        } catch (const std::exception&) {
            std::cout << "Date invalide, recommence.\n";
        }
    }
}

void afficherUsagers(const AnnuaireUsagers& annuaire) {
    for (const Usager& u : annuaire.usagers()) {
        std::cout << u.identifiant << "  " << u.nomComplet << "  ("
                  << (u.type == TypeUsager::Etudiant ? "etudiant" : "enseignant")
                  << ")\n";
    }
}

void afficherEmprunt(const Emprunt& e, Date jour) {
    std::cout << e.numeroExemplaire() << "  " << e.matricule()
              << "  emprunte le " << dateEnTexte(e.dateEmprunt())
              << ", retour prevu le " << dateEnTexte(e.dateRetourPrevue());
    if (e.estRendu()) {
        std::cout << ", rendu le " << dateEnTexte(e.dateRetourReel().value());
    } else if (e.estEnRetard(jour)) {
        std::cout << ", EN RETARD de " << e.joursDeRetard(jour).count()
                  << " jour(s)";
    }
    std::cout << '\n';
}

void exporterCSV(const ServiceEmprunts& service,
                 const std::filesystem::path& chemin) {
    std::ofstream flux{chemin, std::ios::binary};
    if (!flux) {
        throw uin::ErreurFichier{"impossible d'ecrire " + chemin.string()};
    }
    flux << "\xEF\xBB\xBF"; // BOM : Excel reconnait l'UTF-8
    flux << "exemplaire;usager;date_emprunt;retour_prevu;retour_reel\n";
    for (const Emprunt& e : service.emprunts()) {
        flux << e.numeroExemplaire() << ';' << e.matricule() << ';'
             << dateEnTexte(e.dateEmprunt()) << ';'
             << dateEnTexte(e.dateRetourPrevue()) << ';';
        if (e.estRendu()) {
            flux << dateEnTexte(e.dateRetourReel().value());
        }
        flux << '\n';
    }
}

void afficherAide() {
    std::cout << "Usage : uin-bibliotheque [--campus FICHIER] "
                 "[--donnees FICHIER]\n"
                 "        uin-bibliotheque --aide | --version\n";
}

} // namespace

int main(int argc, char* argv[]) {
    std::filesystem::path fichierCampus = "donnees.json";
    std::filesystem::path fichierDonnees = "emprunts.json";
    for (int i = 1; i < argc; ++i) {
        const std::string option = argv[i];
        if (option == "--aide") {
            afficherAide();
            return 0;
        }
        if (option == "--version") {
            std::cout << "uin-bibliotheque 1.0\n";
            return 0;
        }
        if ((option == "--campus" || option == "--donnees") && i + 1 < argc) {
            (option == "--campus" ? fichierCampus : fichierDonnees) = argv[++i];
        } else {
            std::cerr << "Option inconnue ou incomplete : " << option << '\n';
            afficherAide();
            return 1;
        }
    }

    try {
        const AnnuaireUsagers annuaire{uin::charger(fichierCampus)};
        ServiceEmprunts service;
        if (std::filesystem::exists(fichierDonnees)) {
            service = chargerEmprunts(fichierDonnees);
            for (const Emprunt& e : service.emprunts()) {
                if (!annuaire.trouver(e.matricule()).has_value()) {
                    throw uin::FormatInvalide{fichierDonnees.string()
                                              + " : usager inconnu "
                                              + e.matricule()};
                }
            }
        }

        std::cout << "Bibliotheque universitaire - emprunts\n"
                  << annuaire.usagers().size() << " usagers, "
                  << service.emprunts().size() << " emprunts charges.\n";

        while (true) {
            std::cout << "\n1. Lister les usagers\n"
                         "2. Emprunter un exemplaire\n"
                         "3. Rendre un exemplaire\n"
                         "4. Prolonger un emprunt\n"
                         "5. Lister les emprunts en cours\n"
                         "6. Rapport des retards\n"
                         "7. Exporter les emprunts en CSV\n"
                         "0. Quitter (sauvegarde automatique)\n";
            const int choix = uin::lireEntier("Choix : ", 0, 7);
            try {
                switch (choix) {
                case 0:
                    sauvegarderEmprunts(service, fichierDonnees);
                    std::cout << "Emprunts sauvegardes dans "
                              << fichierDonnees << ".\n";
                    return 0;
                case 1:
                    afficherUsagers(annuaire);
                    break;
                case 2: {
                    const std::string id =
                        uin::lireTexteNonVide("Identifiant de l'usager : ");
                    const auto usager = annuaire.trouver(id);
                    if (!usager.has_value()) {
                        throw ErreurBibliotheque{"usager inconnu : " + id};
                    }
                    const NumeroExemplaire exemplaire{
                        uin::lireTexteNonVide("Numero d'exemplaire : ")};
                    const Emprunt& e = service.emprunter(
                        exemplaire, id, usager->type, lireDate("Date d'emprunt"));
                    std::cout << "Emprunt enregistre, retour prevu le "
                              << dateEnTexte(e.dateRetourPrevue()) << ".\n";
                    break;
                }
                case 3: {
                    const NumeroExemplaire exemplaire{
                        uin::lireTexteNonVide("Numero d'exemplaire : ")};
                    service.rendre(exemplaire, lireDate("Date de retour"));
                    std::cout << "Retour enregistre.\n";
                    break;
                }
                case 4: {
                    const NumeroExemplaire exemplaire{
                        uin::lireTexteNonVide("Numero d'exemplaire : ")};
                    const Emprunt* enCours = nullptr;
                    for (const Emprunt& e : service.emprunts()) {
                        if (e.numeroExemplaire() == exemplaire && !e.estRendu()) {
                            enCours = &e;
                        }
                    }
                    if (enCours == nullptr) {
                        throw ErreurBibliotheque{
                            "exemplaire non emprunte : " + exemplaire.valeur()};
                    }
                    const auto usager = annuaire.trouver(enCours->matricule());
                    service.prolonger(exemplaire, usager->type);
                    std::cout << "Emprunt prolonge.\n";
                    break;
                }
                case 5: {
                    int nombre = 0;
                    for (const Emprunt& e : service.emprunts()) {
                        if (!e.estRendu()) {
                            afficherEmprunt(e, aujourdHui());
                            ++nombre;
                        }
                    }
                    if (nombre == 0) {
                        std::cout << "Aucun emprunt en cours.\n";
                    }
                    break;
                }
                case 6: {
                    const Date jour = lireDate("Date du rapport");
                    int nombre = 0;
                    for (const Emprunt& e : service.emprunts()) {
                        if (!e.estRendu() && e.estEnRetard(jour)) {
                            afficherEmprunt(e, jour);
                            ++nombre;
                        }
                    }
                    std::cout << nombre << " emprunt(s) en retard.\n";
                    break;
                }
                case 7: {
                    const std::string chemin =
                        uin::lireTexteNonVide("Fichier CSV a creer : ");
                    exporterCSV(service, chemin);
                    std::cout << "Export ecrit dans " << chemin << ".\n";
                    break;
                }
                }
            } catch (const ErreurBibliotheque& e) {
                std::cout << "Refuse : " << e.what() << '\n';
            }
        }
    } catch (const uin::SaisieInterrompue&) {
        std::cout << "\nSaisie interrompue.\n";
        return 2;
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
