#include "uincampus/uincampus.hpp"

#include <iostream>
#include <print>

int main() {
    try {
        std::println("UIN-Campus - Systeme de gestion academique");
        std::println("Version {}", uin::version());
        std::println("------------------------------------------");

        // --- Saisie étudiant ---
        std::string matricule = uin::lireTexteNonVide("Matricule : ");
        std::string nom = uin::lireTexteNonVide("Nom : ");
        std::string prenom = uin::lireTexteNonVide("Prenom : ");

        uin::Etudiant etudiant{matricule, nom, prenom};

        // --- Saisie des UE ---
        int nbUE = uin::lireEntier("Nombre d'UE (1-10) : ", 1, 10);
        for (int i = 0; i < nbUE; ++i) {
            std::println("\n--- UE {} ---", i + 1);
            std::string code = uin::lireTexteNonVide("Code UE : ");
            std::string intitule = uin::lireTexteNonVide("Intitule : ");
            int coeff = uin::lireEntier("Coefficient (1-10) : ", 1, 10);
            int credits = uin::lireEntier("Credits (1-30) : ", 1, 30);
            uin::Note note = uin::lireNote("Note (0-20) : ");

            uin::UE ue{code, intitule, coeff, credits};
            etudiant.enregistrerResultat(ue, note);
        }

        // --- Relevé : main ne calcule RIEN, il demande aux objets ---
        std::println("\n========== RELEVE DE NOTES ==========");
        std::println("Etudiant : {} ({})", etudiant.nomComplet(), etudiant.matricule());
        std::println("------------------------------------------");
        for (const auto& r : etudiant.resultats()) {
            std::println("{} - {} | coeff {} | {} credits | note : {} {}",
                r.ue.code(), r.ue.intitule(), r.ue.coefficient(), r.ue.credits(),
                r.note.valeur(), r.note.estValidee() ? "Validee" : "Non validee");
        }
        std::println("------------------------------------------");
        std::println("Moyenne : {:.2f}", etudiant.moyenne());
        std::println("Mention : {}", uin::libelle(etudiant.mention()));
        std::println("Credits inscrits : {}", etudiant.creditsInscrits());
        std::println("Credits obtenus : {}", etudiant.creditsObtenus());

        return 0;
    } catch (const std::exception& e) {
        std::println("Erreur : {}", e.what());
        return 1;
    }
}