#pragma once

#include <algorithm>
#include <chrono>
#include <stdexcept>
#include <string>
#include <vector>

#include "uincampus/bibliotheque/emprunt.hpp"
#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"
#include "uincampus/bibliotheque/regle_emprunt.hpp"

namespace uin::bibliotheque {

// Gere l'ensemble des emprunts et applique les regles entre eux :
//  - BIB-02 : un exemplaire deja emprunte ne peut pas etre reemprunte
//  - BIB-03 : le quota depend du type d'usager
//  - BIB-04 : un usager en retard est suspendu, 1 jour de retard = 1 jour de suspension
// Toute operation refusee ne modifie rien : garantie forte.
class ServiceEmprunts {
public:
    // Enregistre un emprunt. Leve std::logic_error si une regle est violee.
    const Emprunt& emprunter(const NumeroExemplaire& numeroExemplaire,
                             const std::string& matricule,
                             TypeUsager type, Date date) {
        if (estEmprunte(numeroExemplaire)) {
            throw ErreurBibliotheque{"exemplaire deja emprunte : " + numeroExemplaire.valeur()};
        }
        if (estSuspendu(matricule, date)) {
            throw ErreurBibliotheque{"usager suspendu pour retard : " + matricule};
        }
        auto regle = creerRegle(type);
        if (nombreEmpruntsEnCours(matricule) >= regle->quota()) {
            throw ErreurBibliotheque{"quota d'emprunts atteint pour : " + matricule};
        }
        emprunts_.emplace_back(numeroExemplaire, matricule, date, *regle);
        return emprunts_.back();
    }

    // BIB-02 : enregistrer le retour d'un exemplaire.
    // Refuse si l'exemplaire n'est pas emprunte.
    void rendre(const NumeroExemplaire& numeroExemplaire, Date date) {
        Emprunt* emprunt = trouverEnCours(numeroExemplaire);
        if (emprunt == nullptr) {
            throw ErreurBibliotheque{"exemplaire non emprunte : " + numeroExemplaire.valeur()};
        }
        emprunt->rendre(date);
    }

    // Fonctionnalite avancee : prolonger l'emprunt en cours d'un exemplaire.
    void prolonger(const NumeroExemplaire& numeroExemplaire, TypeUsager type) {
        Emprunt* emprunt = trouverEnCours(numeroExemplaire);
        if (emprunt == nullptr) {
            throw ErreurBibliotheque{"exemplaire non emprunte : " + numeroExemplaire.valeur()};
        }
        auto regle = creerRegle(type);
        emprunt->prolonger(*regle);
    }

    [[nodiscard]] bool estEmprunte(const NumeroExemplaire& numeroExemplaire) const {
        return std::any_of(emprunts_.begin(), emprunts_.end(),
                           [&](const Emprunt& e) {
                               return e.numeroExemplaire() == numeroExemplaire
                                   && !e.estRendu();
                           });
    }

    [[nodiscard]] int nombreEmpruntsEnCours(const std::string& matricule) const {
        return static_cast<int>(std::count_if(
            emprunts_.begin(), emprunts_.end(),
            [&](const Emprunt& e) {
                return e.matricule() == matricule && !e.estRendu();
            }));
    }

    // BIB-04 : suspendu si un retard en cours, ou si la suspension
    // d'un retour en retard n'est pas encore terminee.
    [[nodiscard]] bool estSuspendu(const std::string& matricule, Date date) const {
        return std::any_of(emprunts_.begin(), emprunts_.end(),
                           [&](const Emprunt& e) {
                               if (e.matricule() != matricule) {
                                   return false;
                               }
                               if (!e.estRendu()) {
                                   return e.estEnRetard(date);
                               }
                               const auto finSuspension = ajouterJours(
                                   e.dateRetourReel().value(), e.penalite(date));
                               return e.penalite(date) > std::chrono::days{0}
                                   && date <= finSuspension;
                           });
    }


    // Persistance : reinjecte un emprunt lu depuis le fichier.
    // Refuse si le meme exemplaire est deja emprunte dans les donnees chargees.
    void restaurer(Emprunt emprunt) {
        if (!emprunt.estRendu() && estEmprunte(emprunt.numeroExemplaire())) {
            throw ErreurBibliotheque{"donnees incoherentes, exemplaire emprunte deux fois : "
                                   + emprunt.numeroExemplaire().valeur()};
        }
        emprunts_.push_back(std::move(emprunt));
    }

    // BIB-04 : tous les emprunts en retard a une date donnee.
    [[nodiscard]] std::vector<const Emprunt*> retards(Date date) const {
        std::vector<const Emprunt*> resultat;
        for (const Emprunt& e : emprunts_) {
            if (!e.estRendu() && e.estEnRetard(date)) {
                resultat.push_back(&e);
            }
        }
        return resultat;
    }

    [[nodiscard]] const std::vector<Emprunt>& emprunts() const noexcept {
        return emprunts_;
    }

private:
    [[nodiscard]] Emprunt* trouverEnCours(const NumeroExemplaire& numeroExemplaire) {
        auto it = std::find_if(emprunts_.begin(), emprunts_.end(),
                               [&](const Emprunt& e) {
                                   return e.numeroExemplaire() == numeroExemplaire
                                       && !e.estRendu();
                               });
        return it == emprunts_.end() ? nullptr : &(*it);
    }

    std::vector<Emprunt> emprunts_;
};

} // namespace uin::bibliotheque
