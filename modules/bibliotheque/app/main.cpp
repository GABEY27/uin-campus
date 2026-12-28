// Demonstration de la partie emprunts - Sujet 1, bibliotheque universitaire.
// Scenario : emprunt, quota, double emprunt, retard, suspension,
//            prolongation, sauvegarde et rechargement JSON.
#include <chrono>
#include <iostream>

#include "uincampus/bibliotheque/persistence_emprunts.hpp"

namespace {
using namespace std::chrono;
using uin::bibliotheque::Date;

void titre(const char* texte) { std::cout << "\n== " << texte << " ==\n"; }

template <typename Action>
void refuser(const char* quoi, Action&& action) {
    try {
        action();
        std::cout << quoi << " : accepte (inattendu)\n";
    } catch (const std::exception& e) {
        std::cout << quoi << " : refuse, " << e.what() << '\n';
    }
}
} // namespace

int main() {
    using namespace uin::bibliotheque;
    const Date jour{year{2026}, month{12}, day{27}};
    ServiceEmprunts service;

    titre("BIB-02 : regles selon le type d'usager");
    service.emprunter("EX-001", "ETU-001", TypeUsager::Etudiant, jour);
    std::cout << "Etudiant ETU-001 emprunte EX-001, retour prevu le "
              << dateEnTexte(service.emprunts().back().dateRetourPrevue())
              << " (14 jours)\n";
    service.emprunter("EX-002", "ENS-001", TypeUsager::Enseignant, jour);
    std::cout << "Enseignant ENS-001 emprunte EX-002, retour prevu le "
              << dateEnTexte(service.emprunts().back().dateRetourPrevue())
              << " (30 jours)\n";

    titre("BIB-03 : quota et double emprunt");
    service.emprunter("EX-003", "ETU-001", TypeUsager::Etudiant, jour);
    service.emprunter("EX-004", "ETU-001", TypeUsager::Etudiant, jour);
    std::cout << "ETU-001 a maintenant 3 emprunts en cours\n";
    refuser("4e emprunt de ETU-001", [&] {
        service.emprunter("EX-005", "ETU-001", TypeUsager::Etudiant, jour);
    });
    refuser("Emprunt de EX-001 deja sorti", [&] {
        service.emprunter("EX-001", "ETU-002", TypeUsager::Etudiant, jour);
    });

    titre("Prolongation");
    service.prolonger("EX-002", TypeUsager::Enseignant);
    std::cout << "EX-002 prolonge, nouveau retour prevu le "
              << dateEnTexte(service.emprunts()[1].dateRetourPrevue()) << '\n';

    titre("BIB-04 : retard et suspension");
    service.rendre("EX-001", Date{year{2027}, month{1}, day{13}});
    std::cout << "EX-001 rendu le 2027-01-13 : "
              << service.emprunts()[0].joursDeRetard(jour).count()
              << " jours de retard\n";
    service.rendre("EX-003", Date{year{2027}, month{1}, day{10}});
    service.rendre("EX-004", Date{year{2027}, month{1}, day{10}});
    refuser("Nouvel emprunt de ETU-001 le 2027-01-14", [&] {
        service.emprunter("EX-006", "ETU-001", TypeUsager::Etudiant,
                          Date{year{2027}, month{1}, day{14}});
    });
    service.emprunter("EX-006", "ETU-001", TypeUsager::Etudiant,
                      Date{year{2027}, month{1}, day{17}});
    std::cout << "Le 2027-01-17, suspension terminee : emprunt accepte\n";

    titre("Persistance JSON versionnee");
    sauvegarderEmprunts(service, "/tmp/demo_emprunts.json");
    ServiceEmprunts relu = chargerEmprunts("/tmp/demo_emprunts.json");
    std::cout << relu.emprunts().size()
              << " emprunts sauvegardes puis relus, EX-002 toujours sorti : "
              << (relu.estEmprunte("EX-002") ? "oui" : "non") << '\n';

    std::cout << "\nDemonstration terminee.\n";
    return 0;
}
