#include "uincampus/uincampus.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <print>
#include <sstream>
#include <utility>
#include <vector>

namespace {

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

void afficherSignataire(const uin::Personne& personne) {
    std::println("{} [{}]", personne.nomComplet(), personne.statut());
}

void afficherReleve(const uin::Etudiant& etudiant) {
    std::println("\n--- {} ({}) ---", etudiant.nomComplet(), etudiant.matricule());
    for (const auto& r : etudiant.resultats()) {
        std::println("{} - {} | {} | coeff {} | {} credits | note : {} {}",
            r.ue.code(), r.ue.intitule(), r.ue.mode().libelle(),
            r.ue.coefficient(), r.ue.credits(),
            r.note, r.note.estValidee() ? "Validee" : "Non validee");
    }
    std::println("Moyenne : {:.2f} | Mention : {} | Credits : {}/{}",
        etudiant.moyenne(), etudiant.mention(),
        etudiant.creditsObtenus(), etudiant.creditsInscrits());
}

} // namespace

int main() {
    try {
        std::println("UIN-Campus - Systeme de gestion academique");
        std::println("Version {}", uin::version());
        std::println("------------------------------------------");

        std::string nomPromotion = uin::lireTexteNonVide("Nom de la promotion : ");
        int annee = uin::lireEntier("Annee (ex. 2026) : ", 2000, 2100);
        uin::Promotion promotion{nomPromotion, annee};
        uin::Matricule::Generateur generateur{annee};

        uin::Enseignant responsable = saisirEnseignant();
        uin::Administratif agent = saisirAdministratif();

        int nbUE = uin::lireEntier("\nNombre d'UE (1-10) : ", 1, 10);
        std::vector<uin::UE> catalogue;
        for (int i = 0; i < nbUE; ++i) {
            std::println("\n--- UE {} ---", i + 1);
            catalogue.push_back(saisirUE());
            responsable.attribuerUE(catalogue.back());
        }

        int nbEtudiants = uin::lireEntier("\nNombre d'etudiants (1-50) : ", 1, 50);
        for (int i = 0; i < nbEtudiants; ++i) {
            std::println("\n--- Etudiant {} ---", i + 1);
            std::string saisie = uin::lireTexte("Matricule (Entree = automatique) : ");
            uin::Matricule matricule = saisie.empty()
                ? generateur.prochain()
                : uin::Matricule{saisie};
            std::println("Matricule attribue : {}", matricule);
            if (promotion.chercher(matricule.valeur()) != nullptr) {
                std::println("Deja inscrit, etudiant ignore.");
                continue;
            }
            std::string nom = uin::lireTexteNonVide("Nom : ");
            std::string prenom = uin::lireTexteNonVide("Prenom : ");
            uin::Etudiant etudiant{{.matricule = matricule, .nom = nom, .prenom = prenom}};
            for (const auto& ue : catalogue) {
                std::println("UE {} ({})", ue.code(), ue.mode().libelle());
                std::vector<uin::Note> epreuves;
                for (const std::string& nomEpreuve : ue.mode().nomsEpreuves()) {
                    epreuves.push_back(
                        uin::lireNote("  Note " + nomEpreuve + " (0-20) : "));
                }
                uin::Note note = ue.calculerNote(epreuves);
                std::println("  Note calculee : {}", note);
                etudiant.enregistrerResultat(ue, note);
            }
            promotion.inscrire(std::move(etudiant));
        }

        std::println("\n========== RELEVES {} {} ==========", promotion.nom(), promotion.annee());
        for (const auto& etudiant : promotion.etudiants()) {
            afficherReleve(etudiant);
        }

        std::println("\n========== CLASSEMENT ==========");
        for (const auto& ligne : promotion.classement()) {
            const uin::Etudiant* e = ligne.etudiant;
            std::println("{}. {} ({}) : {:.2f}", ligne.rang, e->nomComplet(),
                         e->matricule(), e->moyenne());
        }

        std::println("\n========== SIGNATURES ==========");
        std::println("Responsable pedagogique : {} ({}, {})",
                     responsable.nomComplet(), uin::libelle(responsable.grade()),
                     responsable.departement());
        std::print("Visa du responsable : ");
        afficherSignataire(responsable);
        std::println("Agent de scolarite : {} ({}, {})",
                     agent.nomComplet(), agent.fonction(), agent.service());
        std::print("Visa de l'agent : ");
        afficherSignataire(agent);

        std::println("\n========== ANNUAIRE ==========");
        std::vector<const uin::Personne*> annuaire{&responsable, &agent};
        for (const auto& etudiant : promotion.etudiants()) {
            annuaire.push_back(&etudiant);
        }
        for (const uin::Personne* personne : annuaire) {
            std::println("{} [{}]", personne->nomComplet(), personne->statut());
        }

        return 0;
    } catch (const std::exception& e) {
        std::println("Erreur : {}", e.what());
        return 1;
    }
}