#pragma once

#include <chrono>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#include "bibliotheque/regle_emprunt.hpp"

namespace biblio {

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
    Emprunt(std::string numeroExemplaire, std::string matricule,
            Date dateEmprunt, const RegleEmprunt& regle)
        : numeroExemplaire_{std::move(numeroExemplaire)},
          matricule_{std::move(matricule)},
          dateEmprunt_{dateEmprunt},
          dateRetourPrevue_{ajouterJours(dateEmprunt, regle.duree())} {
        if (numeroExemplaire_.empty()) {
            throw std::invalid_argument{"numero d'exemplaire vide"};
        }
        if (matricule_.empty()) {
            throw std::invalid_argument{"matricule vide"};
        }
        if (!dateEmprunt_.ok()) {
            throw std::invalid_argument{"date d'emprunt invalide"};
        }
    }

    [[nodiscard]] const std::string& numeroExemplaire() const noexcept {
        return numeroExemplaire_;
    }
    [[nodiscard]] const std::string& matricule() const noexcept { return matricule_; }
    [[nodiscard]] Date dateEmprunt() const noexcept { return dateEmprunt_; }
    [[nodiscard]] Date dateRetourPrevue() const noexcept { return dateRetourPrevue_; }
    [[nodiscard]] std::optional<Date> dateRetourReel() const noexcept {
        return dateRetourReel_;
    }
    [[nodiscard]] bool estRendu() const noexcept { return dateRetourReel_.has_value(); }

    // BIB-02 : enregistrer le retour. Refuse si deja rendu ou si la date est avant l'emprunt.
    void rendre(Date dateRetour) {
        if (estRendu()) {
            throw std::logic_error{"exemplaire deja rendu"};
        }
        if (dateRetour < dateEmprunt_) {
            throw std::invalid_argument{"retour avant l'emprunt"};
        }
        dateRetourReel_ = dateRetour;
    }

    // Fonctionnalite avancee : prolonger de la duree de la regle.
    void prolonger(const RegleEmprunt& regle) {
        if (estRendu()) {
            throw std::logic_error{"impossible de prolonger un emprunt rendu"};
        }
        dateRetourPrevue_ = ajouterJours(dateRetourPrevue_, regle.duree());
    }

    // BIB-04 : nombre de jours de retard a une date donnee. 0 si a temps.
    [[nodiscard]] std::chrono::days joursDeRetard(Date aujourdHui) const noexcept {
        const Date reference = dateRetourReel_.value_or(aujourdHui);
        const auto ecart = std::chrono::sys_days{reference}
                         - std::chrono::sys_days{dateRetourPrevue_};
        return ecart > std::chrono::days{0} ? ecart : std::chrono::days{0};
    }

    // BIB-04 : penalite = 1 jour de suspension par jour de retard.
    [[nodiscard]] std::chrono::days penalite(Date aujourdHui) const noexcept {
        return joursDeRetard(aujourdHui);
    }

    [[nodiscard]] bool estEnRetard(Date aujourdHui) const noexcept {
        return joursDeRetard(aujourdHui) > std::chrono::days{0};
    }

private:
    std::string numeroExemplaire_;
    std::string matricule_;
    Date dateEmprunt_;
    Date dateRetourPrevue_;
    std::optional<Date> dateRetourReel_;
};

} // namespace biblio
