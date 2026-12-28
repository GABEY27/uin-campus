// Tests de la partie emprunts : BIB-02, BIB-03, BIB-04,
// prolongation et persistance JSON.
#include <cassert>
#include <chrono>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "uincampus/bibliotheque/persistence_emprunts.hpp"
#include "uincampus/bibliotheque/usagers.hpp"

namespace {
using namespace std::chrono;
using namespace uin::bibliotheque;

const Date jour{year{2026}, month{12}, day{27}};

template <typename Action>
void doitRefuser(Action&& action) {
    bool refuse = false;
    try {
        action();
    } catch (const std::exception&) {
        refuse = true;
    }
    assert(refuse);
}

void testRegles() {
    Emprunt etudiant{NumeroExemplaire{"EX-001"}, "ETU-001", jour, RegleEtudiant{}};
    assert(etudiant.dateRetourPrevue() == Date(year{2027}, month{1}, day{10}));
    Emprunt enseignant{NumeroExemplaire{"EX-002"}, "ENS-001", jour, RegleEnseignant{}};
    assert(enseignant.dateRetourPrevue() == Date(year{2027}, month{1}, day{26}));
    assert(!etudiant.estRendu());
    std::cout << "BIB-02 regles etudiant 14 jours, enseignant 30 jours : OK\n";
}

void testQuotaEtDoubleEmprunt() {
    ServiceEmprunts service;
    service.emprunter(NumeroExemplaire{"EX-001"}, "ETU-001", TypeUsager::Etudiant, jour);
    service.emprunter(NumeroExemplaire{"EX-002"}, "ETU-001", TypeUsager::Etudiant, jour);
    service.emprunter(NumeroExemplaire{"EX-003"}, "ETU-001", TypeUsager::Etudiant, jour);
    doitRefuser([&] {
        service.emprunter(NumeroExemplaire{"EX-004"}, "ETU-001", TypeUsager::Etudiant, jour);
    });
    doitRefuser([&] {
        service.emprunter(NumeroExemplaire{"EX-001"}, "ETU-002", TypeUsager::Etudiant, jour);
    });
    doitRefuser([&] { service.rendre(NumeroExemplaire{"EX-999"}, jour); });
    std::cout << "BIB-03 quota de 3 et double emprunt refuses : OK\n";
}

void testRetardEtSuspension() {
    ServiceEmprunts service;
    service.emprunter(NumeroExemplaire{"EX-001"}, "ETU-001", TypeUsager::Etudiant, jour);
    service.rendre(NumeroExemplaire{"EX-001"}, Date{year{2027}, month{1}, day{13}});
    assert(service.emprunts()[0].joursDeRetard(jour) == days{3});
    doitRefuser([&] {
        service.emprunter(NumeroExemplaire{"EX-002"}, "ETU-001", TypeUsager::Etudiant,
                          Date{year{2027}, month{1}, day{14}});
    });
    service.emprunter(NumeroExemplaire{"EX-002"}, "ETU-001", TypeUsager::Etudiant,
                      Date{year{2027}, month{1}, day{17}});
    std::cout << "BIB-04 retard de 3 jours, suspension de 3 jours : OK\n";
}


void testPenaliteALaLimite() {
    // Rendu le jour meme de l'echeance : aucun retard, aucune suspension.
    ServiceEmprunts aTemps;
    aTemps.emprunter(NumeroExemplaire{"EX-001"}, "ETU-001", TypeUsager::Etudiant, jour);
    aTemps.rendre(NumeroExemplaire{"EX-001"}, Date{year{2027}, month{1}, day{10}});
    assert(aTemps.emprunts()[0].joursDeRetard(jour) == days{0});
    aTemps.emprunter(NumeroExemplaire{"EX-002"}, "ETU-001", TypeUsager::Etudiant,
                     Date{year{2027}, month{1}, day{10}});

    // Rendu le lendemain de l'echeance : 1 jour de retard,
    // donc 1 jour de suspension.
    ServiceEmprunts enRetard;
    enRetard.emprunter(NumeroExemplaire{"EX-001"}, "ETU-001", TypeUsager::Etudiant, jour);
    enRetard.rendre(NumeroExemplaire{"EX-001"}, Date{year{2027}, month{1}, day{11}});
    assert(enRetard.emprunts()[0].joursDeRetard(jour) == days{1});
    doitRefuser([&] {
        enRetard.emprunter(NumeroExemplaire{"EX-002"}, "ETU-001", TypeUsager::Etudiant,
                           Date{year{2027}, month{1}, day{12}});
    });
    enRetard.emprunter(NumeroExemplaire{"EX-002"}, "ETU-001", TypeUsager::Etudiant,
                       Date{year{2027}, month{1}, day{13}});
    std::cout << "Penalite a la limite, jour meme et lendemain : OK\n";
}


void testAnnuaireUsagers() {
    AnnuaireUsagers annuaire;
    annuaire.ajouter(uin::Etudiant{uin::Etudiant::Identite{
        uin::Matricule{"UIN-2026-001"}, "Gabey", "Chaibou"}});
    annuaire.ajouter(uin::Enseignant{{"Boureima", "M."},
                                uin::Grade::MaitreAssistant, "Informatique"});

    const auto etudiant = annuaire.trouver("UIN-2026-001");
    assert(etudiant.has_value());
    assert(etudiant->type == TypeUsager::Etudiant);
    const auto enseignant = annuaire.trouver("ENS-001");
    assert(enseignant.has_value());
    assert(enseignant->type == TypeUsager::Enseignant);
    assert(!annuaire.trouver("UIN-2026-999").has_value());
    std::cout << "Annuaire des usagers du socle : OK\n";
}

void testProlongation() {
    ServiceEmprunts service;
    service.emprunter(NumeroExemplaire{"EX-001"}, "ENS-001", TypeUsager::Enseignant, jour);
    service.prolonger(NumeroExemplaire{"EX-001"}, TypeUsager::Enseignant);
    assert(service.emprunts()[0].dateRetourPrevue()
           == Date(year{2027}, month{2}, day{25}));
    std::cout << "Prolongation de 30 jours : OK\n";
}

void testPersistance() {
    ServiceEmprunts service;
    service.emprunter(NumeroExemplaire{"EX-001"}, "ETU-001", TypeUsager::Etudiant, jour);
    service.emprunter(NumeroExemplaire{"EX-002"}, "ENS-001", TypeUsager::Enseignant, jour);
    service.rendre(NumeroExemplaire{"EX-001"}, Date{year{2027}, month{1}, day{13}});

    sauvegarderEmprunts(service, "/tmp/test_emprunts.json");
    ServiceEmprunts relu = chargerEmprunts("/tmp/test_emprunts.json");
    assert(relu.emprunts().size() == 2);
    assert(relu.emprunts()[0].estRendu());
    assert(relu.estEmprunte(NumeroExemplaire{"EX-002"}));

    { std::ofstream{"/tmp/corrompu.json"} << "{ ceci n'est pas du json"; }
    doitRefuser([] { (void)chargerEmprunts("/tmp/corrompu.json"); });

    {
        std::ofstream sortie{"/tmp/date_invalide.json"};
        sortie << R"({"version":1,"emprunts":[{"exemplaire":NumeroExemplaire{"EX-009"},)"
               << R"("matricule":"ETU-009","date_emprunt":"2026-02-30",)"
               << R"("date_retour_prevue":"2026-03-16","date_retour_reel":null}]})";
    }
    doitRefuser([] { (void)chargerEmprunts("/tmp/date_invalide.json"); });
    std::cout << "Persistance JSON, aller-retour et refus : OK\n";
}
} // namespace

int main() {
    testRegles();
    testQuotaEtDoubleEmprunt();
    testRetardEtSuspension();
    testPenaliteALaLimite();
    testAnnuaireUsagers();
    testProlongation();
    testPersistance();
    std::cout << "Tous les tests des emprunts passent.\n";
    return 0;
}
