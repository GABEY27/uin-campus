#pragma once
#include "uincampus/etudiant.hpp"

#include <cstddef>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>

namespace uin {

// Foncteur de tri : moyenne décroissante, matricule croissant à égalité.
struct TriParMoyenne {
    [[nodiscard]] bool operator()(const Etudiant& a, const Etudiant& b) const {
        if (a.moyenne() != b.moyenne()) {
            return a.moyenne() > b.moyenne();
        }
        return a.matricule() < b.matricule();
    }
};

class Promotion {
public:
    static constexpr std::size_t effectifMax = 200;

    struct LigneClassement {
        int rang;
        const Etudiant* etudiant;
    };

    Promotion(std::string nom, int annee);

    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] int annee() const;
    [[nodiscard]] std::size_t taille() const;
    [[nodiscard]] const std::vector<Etudiant>& etudiants() const;

    void inscrire(Etudiant etudiant);

    [[nodiscard]] const Etudiant* chercher(const std::string& matricule) const;
    [[nodiscard]] Etudiant* chercher(const std::string& matricule);

    bool retirer(const std::string& matricule);

    [[nodiscard]] std::vector<LigneClassement> classement() const;

    // Accès par indice, contrôlé.
    [[nodiscard]] Etudiant& operator[](std::size_t indice) {
        if (indice >= etudiants_.size()) {
            throw std::out_of_range("Indice hors promotion");
        }
        return etudiants_[indice];
    }
    [[nodiscard]] const Etudiant& operator[](std::size_t indice) const {
        if (indice >= etudiants_.size()) {
            throw std::out_of_range("Indice hors promotion");
        }
        return etudiants_[indice];
    }

    friend std::ostream& operator<<(std::ostream& os, const Promotion& promotion) {
        return os << promotion.nom_ << " (" << promotion.annee_ << ") - "
                  << promotion.etudiants_.size() << " etudiant(s)";
    }

private:
    std::string nom_;
    int annee_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin