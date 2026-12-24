#pragma once
#include "uincampus/etudiant.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace uin {

class Promotion {
public:
    // Constante de classe : une seule valeur pour toutes les promotions.
    static constexpr std::size_t effectifMax = 200;

    // Type imbriqué : une ligne du classement, rang ex æquo compris.
    struct LigneClassement {
        int rang;
        const Etudiant* etudiant;
    };

    Promotion(std::string nom, int annee);

    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] int annee() const;
    [[nodiscard]] std::size_t taille() const;
    [[nodiscard]] const std::vector<Etudiant>& etudiants() const;

    // Paramètre puits. Lève si matricule déjà présent ou effectif plein.
    void inscrire(Etudiant etudiant);

    [[nodiscard]] const Etudiant* chercher(const std::string& matricule) const;
    [[nodiscard]] Etudiant* chercher(const std::string& matricule);

    bool retirer(const std::string& matricule);

    // Rang ex æquo au centième : 1, 2, 2, 4.
    [[nodiscard]] std::vector<LigneClassement> classement() const;

private:
    std::string nom_;
    int annee_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin