// Test de fusion catalogue + emprunts via la classe Bibliotheque.
#include <cassert>
#include <chrono>
#include <iostream>
#include <stdexcept>

#include "uincampus/bibliotheque/bibliotheque.hpp"

namespace {
using namespace std::chrono;
using namespace uin::bibliotheque;
const Date jour{year{2026}, month{12}, day{29}};

template <typename Action>
void doitRefuser(Action&& action) {
    bool refuse = false;
    try { action(); } catch (const std::exception&) { refuse = true; }
    assert(refuse);
}
} // namespace

int main() {
    Bibliotheque bibliotheque;
    bibliotheque.ajouterOuvrage(Ouvrage{"978-0131103627", "Le langage C", "Kernighan et Ritchie", 1988});
    bibliotheque.ajouterExemplaire(NumeroExemplaire{"EX-001"}, "978-0131103627");
    bibliotheque.ajouterExemplaire(NumeroExemplaire{"EX-002"}, "978-0131103627");
    assert(bibliotheque.exemplairesDisponibles("978-0131103627").size() == 2);

    // Exemplaire absent du catalogue : refuse, meme si le service
    // d'emprunts seul l'aurait accepte.
    doitRefuser([&] {
        bibliotheque.emprunter(NumeroExemplaire{"EX-999"}, "ETU-001", TypeUsager::Etudiant, jour);
    });

    bibliotheque.emprunter(NumeroExemplaire{"EX-001"}, "ETU-001", TypeUsager::Etudiant, jour);
    assert(!bibliotheque.estDisponible(NumeroExemplaire{"EX-001"}));
    assert(bibliotheque.estDisponible(NumeroExemplaire{"EX-002"}));
    assert(bibliotheque.exemplairesDisponibles("978-0131103627").size() == 1);
    assert(bibliotheque.rechercher("langage").size() == 1);

    bibliotheque.rendre(NumeroExemplaire{"EX-001"}, jour);
    assert(bibliotheque.estDisponible(NumeroExemplaire{"EX-001"}));

    std::cout << "Fusion catalogue et emprunts : OK\n";
    return 0;
}
