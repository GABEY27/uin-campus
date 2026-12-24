#include "uincampus/uincampus.hpp"

#include <print>
#include <utility>
#include <vector>

namespace {

uin::UE saisirUE() {
    std::string code = uin::lireTexteNonVide("Code UE : ");
    std::string intitule = uin::lireTexteNonVide("Intitule : ");
    int credits = uin::lireEntier("Credits (1-30) : ", 1, 30);
    double coefficient = uin::lireDouble("Coefficient (0 = egal aux credits) : ", 0.0, 30.0);
    if (coefficient == 0.0) {
        return uin::UE{code, intitule, credits};
    }
    return uin::UE{code, intitule, credits, coefficient};
}

void afficherReleve(const uin::Etudiant& etudiant) {
    std::println("\n--- {} ({}) ---", etudiant.nomComplet(), etudiant.matricule().valeur());
    for (const auto& r : etudiant.resultats()) {
        std::println("{} - {} | coeff {} | {} credits | note : {} {}",
            r.ue.code(), r.ue.intitule(), r.ue.coefficient(), r.ue.credits(),
            r.note.valeur(), r.note.estValidee() ? "Validee" : "Non validee");
    }
    std::println("Moyenne : {:.2f} | Mention : {} | Credits : {}/{}",
        etudiant.moyenne(), uin::libelle(etudiant.mention()),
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

        int nbUE = uin::lireEntier("Nombre d'UE (1-10) : ", 1, 10);
        std::vector<uin::UE> catalogue;
        for (int i = 0; i < nbUE; ++i) {
            std::println("\n--- UE {} ---", i + 1);
            catalogue.push_back(saisirUE());
        }

        int nbEtudiants = uin::lireEntier("\nNombre d'etudiants (1-50) : ", 1, 50);
        for (int i = 0; i < nbEtudiants; ++i) {
            std::println("\n--- Etudiant {} ---", i + 1);

            std::string saisie = uin::lireTexte("Matricule (Entree = automatique) : ");
            uin::Matricule matricule = saisie.empty()
                ? generateur.prochain()
                : uin::Matricule{saisie};
            std::println("Matricule attribue : {}", matricule.valeur());

            if (promotion.chercher(matricule.valeur()) != nullptr) {
                std::println("Deja inscrit, etudiant ignore.");
                continue;
            }

            std::string nom = uin::lireTexteNonVide("Nom : ");
            std::string prenom = uin::lireTexteNonVide("Prenom : ");

            uin::Etudiant etudiant{{.matricule = matricule, .nom = nom, .prenom = prenom}};
            for (const auto& ue : catalogue) {
                uin::Note note = uin::lireNote("Note " + ue.code() + " (0-20) : ");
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
                         e->matricule().valeur(), e->moyenne());
        }

        return 0;
    } catch (const std::exception& e) {
        std::println("Erreur : {}", e.what());
        return 1;
    }
}