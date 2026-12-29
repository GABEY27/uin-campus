#pragma once

#include <chrono>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "uincampus/bibliotheque/numero_exemplaire.hpp"
#include "uincampus/bibliotheque/regle_emprunt.hpp"
#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"

namespace uin::bibliotheque {

using Date = std::chrono::year_month_day;

[[nodiscard]] inline Date ajouterJours(Date date, std::chrono::days jours) {
    return Date{std::chrono::sys_days{date} + jours};
}

// Un emprunt : un exemplaire, un usager, une date de depart, une date de retour prevue.
// Invariants :
//  - le numero d'exemplaire et le matricule ne sont jamais vides
//  - la date de retour prevue est toujours apres la date d'emprunt
//  - un emprunt rendu ne peut plus etre prolonge ni rendu une deuxieme fois
class Emprunt {
public:
    Emprunt(NumeroExemplaire numeroExemplaire, std::string matricule,
            Date dateEmprunt, const RegleEmprunt& regle)
        : numeroExemplaire_{std::move(numeroExemplaire)},
          matricule_{std::move(matricule)},
          dateEmprunt_{dateEmprunt},
          dateRetourPrevue_{ajouterJours(dateEmprunt, regle.duree())} {
        verifierInvariants();
    }

    // Reconstruction depuis la persistance : les dates viennent du fichier,
    // elles sont verifiees comme dans le constructeur normal.
    [[nodiscard]] static Emprunt restaurer(NumeroExemplaire numeroExemplaire,
                                           std::string matricule,
                                           Date dateEmprunt,
                                           Date dateRetourPrevue,
                                           std::optional<Date> dateRetourReel) {
        Emprunt emprunt{std::move(numeroExemplaire), std::move(matricule),
                        dateEmprunt, dateRetourPrevue, dateRetourReel, Restauration{}};
        emprunt.verifierInvariants();
        return emprunt;
    }

    [[nodiscard]] const NumeroExemplaire& numeroExemplaire() const noexcept {
        return numeroExemplaire_;
    }
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] Date dateEmprunt() const noexcept { return dateEmprunt_; }
    [[nodiscard]] Date dateRetourPrevue() const noexcept { return dateRetourPrevue_; }
    [[nodiscard]] std::optional<Date> dateRetourReel() const noexcept {
        return dateRetourReel_;
    }
    [[nodiscard]] bool estRendu() const noexcept { return dateRetourReel_.has_value(); }

    void rendre(Date dateRetour) {
        if (estRendu()) {
            throw ErreurBibliotheque{"exemplaire deja rendu"};
        }
        if (dateRetour < dateEmprunt_) {
            throw ErreurBibliotheque{"retour avant l'emprunt"};
        }
        dateRetourReel_ = dateRetour;
    }

    void prolonger(const RegleEmprunt& regle) {
        if (estRendu()) {
            throw ErreurBibliotheque{"impossible de prolonger un emprunt rendu"};
        }
        dateRetourPrevue_ = ajouterJours(dateRetourPrevue_, regle.duree());
    }

    [[nodiscard]] std::chrono::days joursDeRetard(Date aujourdHui) const noexcept {
        const Date reference = dateRetourReel_.value_or(aujourdHui);
        const auto ecart = std::chrono::sys_days{reference}
                         - std::chrono::sys_days{dateRetourPrevue_};
        return ecart > std::chrono::days{0} ? ecart : std::chrono::days{0};
    }

    [[nodiscard]] std::chrono::days penalite(Date aujourdHui) const noexcept {
        return joursDeRetard(aujourdHui);
    }

    [[nodiscard]] bool estEnRetard(Date aujourdHui) const noexcept {
        return joursDeRetard(aujourdHui) > std::chrono::days{0};
    }

private:
    struct Restauration {};

    Emprunt(NumeroExemplaire numeroExemplaire, std::string matricule,
            Date dateEmprunt, Date dateRetourPrevue,
            std::optional<Date> dateRetourReel, Restauration)
        : numeroExemplaire_{std::move(numeroExemplaire)},
          matricule_{std::move(matricule)},
          dateEmprunt_{dateEmprunt},
          dateRetourPrevue_{dateRetourPrevue},
          dateRetourReel_{dateRetourReel} {}

    void verifierInvariants() const {
        if (numeroExemplaire_.valeur().empty()) {
            throw ErreurBibliotheque{"numero d'exemplaire vide"};
        }
        if (matricule_.empty()) {
            throw ErreurBibliotheque{"matricule vide"};
        }
        if (!dateEmprunt_.ok() || !dateRetourPrevue_.ok()) {
            throw ErreurBibliotheque{"date invalide"};
        }
        if (dateRetourPrevue_ <= dateEmprunt_) {
            throw ErreurBibliotheque{"retour prevu avant ou le jour de l'emprunt"};
        }
        if (dateRetourReel_.has_value()
            && (!dateRetourReel_->ok() || *dateRetourReel_ < dateEmprunt_)) {
            throw ErreurBibliotheque{"date de retour reel invalide"};
        }
    }

    NumeroExemplaire numeroExemplaire_;
    std::string matricule_;
    Date dateEmprunt_;
    Date dateRetourPrevue_;
    std::optional<Date> dateRetourReel_;
};

} // namespace uin::bibliotheque
