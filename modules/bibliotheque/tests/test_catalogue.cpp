// Tests de la partie catalogue : BIB-01 et BIB-05.
#include <cassert>
#include <iostream>
#include <stdexcept>

#include "uincampus/bibliotheque/catalogue.hpp"

namespace {
using namespace uin::bibliotheque;

template <typename Action>
void doitRefuser(Action&& action) {
    bool refuse = false;
    try { action(); } catch (const std::exception&) { refuse = true; }
    assert(refuse);
}

Catalogue catalogueExemple() {
    Catalogue catalogue;
    catalogue.ajouterOuvrage(Ouvrage{"978-0131103627", "Le langage C", "Kernighan et Ritchie", 1988});
    catalogue.ajouterOuvrage(Ouvrage{"978-0321563842", "The C++ Programming Language", "Stroustrup", 2013});
    catalogue.ajouterExemplaire(NumeroExemplaire{"EX-001"}, "978-0131103627");
    catalogue.ajouterExemplaire(NumeroExemplaire{"EX-002"}, "978-0131103627");
    catalogue.ajouterExemplaire(NumeroExemplaire{"EX-003"}, "978-0321563842");
    return catalogue;
}

void testAjoutsEtInvariants() {
    Catalogue catalogue = catalogueExemple();
    assert(catalogue.ouvrages().size() == 2);
    assert(catalogue.exemplaires().size() == 3);
    assert(catalogue.exemplairesDe("978-0131103627").size() == 2);
    doitRefuser([&] { catalogue.ajouterOuvrage(Ouvrage{"978-0131103627", "Autre", "X", 2000}); });
    doitRefuser([&] { catalogue.ajouterExemplaire(NumeroExemplaire{"EX-001"}, "978-0321563842"); });
    doitRefuser([&] { catalogue.ajouterExemplaire(NumeroExemplaire{"EX-009"}, "isbn-inconnu"); });
    doitRefuser([] { Ouvrage{"", "Titre", "Auteur", 2000}; });
    doitRefuser([] { Ouvrage{"isbn", "Titre", "Auteur", 1200}; });
    std::cout << "BIB-01 ouvrages, exemplaires et invariants : OK\n";
}

void testRecherche() {
    Catalogue catalogue = catalogueExemple();
    assert(catalogue.rechercher("langage").size() == 1);
    assert(catalogue.rechercher("STROUSTRUP").size() == 1);
    assert(catalogue.rechercher("c").size() == 2);
    assert(catalogue.rechercher("python").empty());
    assert(catalogue.rechercher("").size() == 2);
    std::cout << "BIB-05 recherche titre et auteur, casse ignoree : OK\n";
}

void testLienExemplaireOuvrage() {
    Catalogue catalogue = catalogueExemple();
    assert(catalogue.contientExemplaire(NumeroExemplaire{"EX-003"}));
    assert(!catalogue.contientExemplaire(NumeroExemplaire{"EX-999"}));
    auto ouvrage = catalogue.ouvrageDe(NumeroExemplaire{"EX-003"});
    assert(ouvrage.has_value() && ouvrage->auteur() == "Stroustrup");
    assert(!catalogue.ouvrageDe(NumeroExemplaire{"EX-999"}).has_value());
    std::cout << "Lien exemplaire vers ouvrage par NumeroExemplaire : OK\n";
}
} // namespace

int main() {
    testAjoutsEtInvariants();
    testRecherche();
    testLienExemplaireOuvrage();
    std::cout << "Tous les tests catalogue passent.\n";
    return 0;
}
