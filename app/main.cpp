#include "uincampus/uincampus.hpp"

#include <algorithm>
#include <iostream>
#include <print>
#include <sstream>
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
            r.note, r.note.estValidee() ? "Validee" : "Non validee");
    }
    std::println("Moyenne : {:.2f} | Mention : {} | Credits : {}/{}",
        etudiant.moyenne(), etudiant.mention(),
        etudiant.creditsObtenus(), etudiant.creditsInscrits());
}

void demonstrationOperateurs(uin::Promotion& promotion) {
    using namespace uin::litteraux;

    std::println("\n========== TP11 : OPERATEURS ==========");

    // Littéraux, +, -, unaire -, +=, -=
    uin::Note note = 14.5_note;
    std::println("Litteral : {}", note);
    std::println("note + 2 = {}", note + 2.0);
    std::println("note - 2 = {}", note - 2.0);
    std::println("-note (complement a 20) = {}", -note);
    note += 1.0;
    std::println("Apres += 1 : {:.2f}", note);
    note -= 0.5;
    std::println("Apres -= 0.5 : {}", note);

    // Comparaisons via <=>
    std::println("15_note > 14_note : {}", 15_note > 14_note);
    std::println("14_note == 14.0_note : {}", 14_note == 14.0_note);

    // << et >>
    std::cout << "operator<< Note : " << note << '\n';
    std::istringstream flux{"12.5"};
    uin::Note lue = 0_note;
    flux >> lue;
    std::println("operator>> Note : {}", lue);
    std::istringstream fluxInvalide{"25"};
    uin::Note refusee = 0_note;
    fluxInvalide >> refusee;
    std::println("operator>> 25 refuse (failbit) : {}", fluxInvalide.fail());

    // Mention : <<, formatter, ++ / --
    uin::Mention mention = uin::Mention::Passable;
    std::cout << "Mention : " << mention << '\n';
    std::println("++mention : {}", ++mention);
    std::println("mention++ : {} puis {}", mention++, mention);
    std::println("--mention : {}", --mention);
    uin::Mention max = uin::Mention::TresBien;
    std::println("++TresBien plafonne : {}", ++max);

    // Matricule : littéral, <<, formatter, <=>
    auto matricule = "UIN-2026-001"_matricule;
    std::cout << "operator<< Matricule : " << matricule << '\n';
    std::println("formatter Matricule : {}", matricule);
    std::println("UIN-2026-001 < UIN-2026-002 : {}",
                 matricule < "UIN-2026-002"_matricule);

    // Promotion : <<, [], foncteur de tri
    std::cout << "operator<< Promotion : " << promotion << '\n';
    if (promotion.taille() > 0) {
        std::cout << "promotion[0] : " << promotion[0] << '\n';
        const uin::Promotion& constPromo = promotion;
        std::cout << "const promotion[0] : " << constPromo[0] << '\n';
    }
    try {
        (void)promotion[999];
    } catch (const std::out_of_range& e) {
        std::println("promotion[999] leve : {}", e.what());
    }

    std::vector<uin::Etudiant> copie = promotion.etudiants();
    std::sort(copie.begin(), copie.end(), uin::TriParMoyenne{});
    std::println("Tri par foncteur TriParMoyenne :");
    for (const auto& e : copie) {
        std::cout << "  " << e << " : " << e.moyenne() << '\n';
    }

    // Erreurs de barème
    try {
        uin::Note trop = 19_note;
        trop += 2.0;
    } catch (const std::invalid_argument& e) {
        std::println("19_note += 2 leve : {}", e.what());
    }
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
            std::println("Matricule attribue : {}", matricule);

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
                         e->matricule(), e->moyenne());
        }

        demonstrationOperateurs(promotion);

        return 0;
    } catch (const std::exception& e) {
        std::println("Erreur : {}", e.what());
        return 1;
    }
}