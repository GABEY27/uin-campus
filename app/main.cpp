#include "uincampus/uincampus.hpp"

#include <filesystem>
#include <iostream>
#include <memory>
#include <optional>
#include <print>
#include <string_view>
#include <utility>
#include <vector>

namespace {

struct Options {
    std::optional<std::filesystem::path> donnees;
    std::optional<std::filesystem::path> exportCsv;
    bool aide = false;
};

Options analyserArguments(int argc, char* argv[]) {
    Options options;
    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];
        if (arg == "--aide" || arg == "-h") {
            options.aide = true;
        } else if (arg == "--donnees" && i + 1 < argc) {
            options.donnees = argv[++i];
        } else if (arg == "--export-csv" && i + 1 < argc) {
            options.exportCsv = argv[++i];
        } else {
            throw std::invalid_argument{"Argument inconnu ou incomplet : " +
                                        std::string{arg}};
        }
    }
    return options;
}

std::unique_ptr<uin::ModeEvaluation> saisirMode() {
    std::println("Mode : 1=Examen seul 2=Controle continu et examen 3=Moyenne des devoirs");
    int choix = uin::lireEntier("Mode (1-3) : ", 1, 3);
    if (choix == 2) {
        double poids = uin::lireDouble("Poids du controle continu (0 a 1, ex. 0.4) : ", 0.0, 1.0);
        return std::make_unique<uin::ControleContinuEtExamen>(poids);
    }
    if (choix == 3) {
        int nombre = uin::lireEntier("Nombre de devoirs (1-10) : ", 1, 10);
        return std::make_unique<uin::MoyenneDesDevoirs>(static_cast<std::size_t>(nombre));
    }
    return std::make_unique<uin::ExamenSeul>();
}

uin::UE saisirUE() {
    std::string code = uin::lireTexteNonVide("Code UE : ");
    std::string intitule = uin::lireTexteNonVide("Intitule : ");
    int credits = uin::lireEntier("Credits (1-30) : ", 1, 30);
    double coefficient = uin::lireDouble("Coefficient (0 = egal aux credits) : ", 0.0, 30.0);
    if (coefficient == 0.0) {
        coefficient = static_cast<double>(credits);
    }
    return uin::UE{code, intitule, credits, coefficient, saisirMode()};
}

uin::Enseignant saisirEnseignant() {
    std::println("\n--- Responsable pedagogique ---");
    std::string nom = uin::lireTexteNonVide("Nom : ");
    std::string prenom = uin::lireTexteNonVide("Prenom : ");
    std::println("Grade : 1=Assistant 2=Maitre-Assistant 3=Maitre de Conferences 4=Professeur");
    int choix = uin::lireEntier("Grade (1-4) : ", 1, 4);
    std::string departement = uin::lireTexteNonVide("Departement : ");
    auto grade = static_cast<uin::Grade>(choix - 1);
    return uin::Enseignant{{.nom = nom, .prenom = prenom}, grade, departement};
}

uin::Administratif saisirAdministratif() {
    std::println("\n--- Agent de scolarite ---");
    std::string nom = uin::lireTexteNonVide("Nom : ");
    std::string prenom = uin::lireTexteNonVide("Prenom : ");
    std::string service = uin::lireTexteNonVide("Service : ");
    std::string fonction = uin::lireTexteNonVide("Fonction : ");
    return uin::Administratif{{.nom = nom, .prenom = prenom}, service, fonction};
}

uin::Matricule saisirMatricule(uin::Matricule::Generateur& generateur) {
    while (true) {
        std::string saisie = uin::lireTexte("Matricule (Entree = automatique) : ");
        if (saisie.empty()) {
            return generateur.prochain();
        }
        try {
            return uin::Matricule{saisie};
        } catch (const std::invalid_argument& e) {
            std::println("Refuse : {}. Reessayez.", e.what());
        }
    }
}

uin::EtatApplication saisirEtat() {
    std::string nomPromotion = uin::lireTexteNonVide("Nom de la promotion : ");
    int annee = uin::lireEntier("Annee (ex. 2026) : ", 2000, 2100);
    uin::Promotion promotion{nomPromotion, annee};
    uin::Matricule::Generateur generateur{annee};

    std::string nomSemestre = uin::lireTexteNonVide("Nom du semestre : ");
    int numeroSemestre = uin::lireEntier("Numero de semestre (1-10) : ", 1, 10);
    uin::Semestre semestre{nomSemestre, numeroSemestre};

    uin::Enseignant responsable = saisirEnseignant();
    uin::Administratif agent = saisirAdministratif();

    int nbUE = uin::lireEntier("\nNombre d'UE (1-10) : ", 1, 10);
    while (static_cast<int>(semestre.ues().size()) < nbUE) {
        std::println("\n--- UE {} ---", semestre.ues().size() + 1);
        try {
            auto ue = semestre.ajouterUE(saisirUE());
            responsable.attribuerUE(ue);
        } catch (const uin::ConflitDonnees& e) {
            std::println("Refusee : {}. Recommencez cette UE.", e.what());
        }
    }
    std::println("\nProgramme {} S{} : {} UE, {} credits",
                 semestre.nom(), semestre.numero(),
                 semestre.ues().size(), semestre.totalCredits());

    int nbEtudiants = uin::lireEntier("\nNombre d'etudiants (1-50) : ", 1, 50);
    for (int i = 0; i < nbEtudiants; ++i) {
        std::println("\n--- Etudiant {} ---", i + 1);
        uin::Matricule matricule = saisirMatricule(generateur);
        std::println("Matricule attribue : {}", matricule);
        std::string nom = uin::lireTexteNonVide("Nom : ");
        std::string prenom = uin::lireTexteNonVide("Prenom : ");
        uin::Etudiant etudiant{{.matricule = matricule, .nom = nom, .prenom = prenom}};
        for (const auto& ue : semestre.ues()) {
            std::println("UE {} ({})", ue->code(), ue->mode().libelle());
            std::vector<uin::Note> epreuves;
            for (const std::string& nomEpreuve : ue->mode().nomsEpreuves()) {
                epreuves.push_back(
                    uin::lireNote("  Note " + nomEpreuve + " (0-20) : "));
            }
            uin::Note note = ue->calculerNote(epreuves);
            std::println("  Note calculee : {}", note);
            etudiant.enregistrerResultat(ue, note);
        }
        try {
            promotion.inscrire(std::move(etudiant));
        } catch (const uin::ConflitDonnees& e) {
            std::println("Inscription refusee : {}. Etudiant ignore.", e.what());
        }
    }

    return uin::EtatApplication{std::move(promotion), std::move(semestre),
                                std::move(responsable), std::move(agent),
                                generateur};
}

void afficherSignataire(const uin::Personne& personne) {
    std::println("{} [{}]", personne.nomComplet(), personne.statut());
}

void afficherReleve(const uin::Etudiant& etudiant) {
    std::println("\n--- {} ({}) ---", etudiant.nomComplet(), etudiant.matricule());
    for (const auto& r : etudiant.resultats()) {
        std::println("{} - {} | {} | coeff {} | {} credits | note : {} {}",
            r.ue->code(), r.ue->intitule(), r.ue->mode().libelle(),
            r.ue->coefficient(), r.ue->credits(),
            r.note, r.note.estValidee() ? "Validee" : "Non validee");
    }
    std::println("Moyenne : {:.2f} | Mention : {} | Credits : {}/{}",
        etudiant.moyenne(), etudiant.mention(),
        etudiant.creditsObtenus(), etudiant.creditsInscrits());
}

void afficherEtat(const uin::EtatApplication& etat) {
    std::println("\n========== RELEVES {} {} ==========",
                 etat.promotion.nom(), etat.promotion.annee());
    for (const auto& etudiant : etat.promotion.etudiants()) {
        afficherReleve(etudiant);
    }

    std::println("\n========== CLASSEMENT ==========");
    for (const auto& ligne : etat.promotion.classement()) {
        const uin::Etudiant* e = ligne.etudiant;
        std::println("{}. {} ({}) : {:.2f}", ligne.rang, e->nomComplet(),
                     e->matricule(), e->moyenne());
    }

    std::println("\n========== SIGNATURES ==========");
    std::print("Visa du responsable : ");
    afficherSignataire(etat.responsable);
    std::print("Visa de l'agent : ");
    afficherSignataire(etat.agent);

    std::println("\n========== PARTAGE DES UE ==========");
    for (const auto& ue : etat.semestre.ues()) {
        std::println("{} partagee par {} proprietaire(s)",
                     ue->code(), ue.use_count());
    }
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        Options options = analyserArguments(argc, argv);
        if (options.aide) {
            std::println("Usage : uin-campus [--donnees fichier.json] "
                         "[--export-csv fichier.csv]");
            return 0;
        }

        std::println("UIN-Campus - Systeme de gestion academique");
        std::println("Version {}", uin::version());
        std::println("------------------------------------------");

        std::optional<uin::EtatApplication> etat;
        if (options.donnees && std::filesystem::exists(*options.donnees)) {
            etat = uin::charger(*options.donnees);
            std::println("Donnees chargees depuis {}", options.donnees->string());
        } else {
            etat = saisirEtat();
            if (options.donnees) {
                uin::sauvegarder(*etat, *options.donnees);
                std::println("\nDonnees sauvegardees dans {}",
                             options.donnees->string());
            }
        }

        afficherEtat(*etat);

        if (options.exportCsv) {
            uin::exporterCSV(*options.exportCsv, etat->promotion);
            std::println("\nClassement exporte dans {}",
                         options.exportCsv->string());
        }

        return 0;
    } catch (const uin::SaisieInterrompue&) {
        std::println("\nSaisie interrompue, programme arrete proprement.");
        return 2;
    } catch (const uin::ErreurUIN& e) {
        std::println("Erreur metier : {}", e.what());
        return 1;
    } catch (const std::exception& e) {
        std::println("Erreur : {}", e.what());
        return 1;
    }
}