#pragma once
#include "uincampus/etudiant.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace uin {

class Promotion {
public:
    Promotion(std::string nom, int annee);

    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] int annee() const;
    [[nodiscard]] std::size_t taille() const;
    [[nodiscard]] const std::vector<Etudiant>& etudiants() const;

    // Paramètre puits : l'étudiant est déplacé dans la promotion.
    // Matricule déjà présent : ignoré, aucun doublon.
    void inscrire(Etudiant etudiant);

    [[nodiscard]] const Etudiant* chercher(const std::string& matricule) const;
    [[nodiscard]] Etudiant* chercher(const std::string& matricule);

    // Retrait par déplacement : le dernier prend la place du retiré.
    bool retirer(const std::string& matricule);

    // Pointeurs triés par moyenne décroissante, sans copier les étudiants.
    // À égalité, l'ordre de saisie est conservé (tri stable).
    [[nodiscard]] std::vector<const Etudiant*> classement() const;

private:
    std::string nom_;
    int annee_;
    std::vector<Etudiant> etudiants_;
};

} // namespace uin