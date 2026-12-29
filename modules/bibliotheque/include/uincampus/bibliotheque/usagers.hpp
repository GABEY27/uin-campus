#pragma once

#include <algorithm>
#include <format>
#include <optional>
#include <string>
#include <vector>

#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"
#include "uincampus/bibliotheque/regle_emprunt.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/persistence.hpp"

namespace uin::bibliotheque {

// Un usager de la bibliotheque, vu par le module emprunts.
// L'etudiant est identifie par son matricule du socle.
// L'enseignant du socle n'a pas de matricule : l'annuaire lui attribue
// un identifiant ENS-001, ENS-002... dans l'ordre d'ajout.
struct Usager {
    std::string identifiant;
    std::string nomComplet;
    TypeUsager type;
};

// Annuaire des usagers connus, construit depuis les donnees du socle
// (EF-C01). Un identifiant absent de l'annuaire est refuse (EF-C03).
class AnnuaireUsagers {
public:
    AnnuaireUsagers() = default;

    explicit AnnuaireUsagers(const EtatApplication& etat) {
        for (const Etudiant& etudiant : etat.promotion.etudiants()) {
            ajouter(etudiant);
        }
        ajouter(etat.responsable);
    }

    void ajouter(const Etudiant& etudiant) {
        ajouterUsager({etudiant.matricule().valeur(), etudiant.nomComplet(),
                       TypeUsager::Etudiant});
    }

    void ajouter(const Enseignant& enseignant) {
        ++nombreEnseignants_;
        ajouterUsager({std::format("ENS-{:03d}", nombreEnseignants_),
                       enseignant.nomComplet(), TypeUsager::Enseignant});
    }

    [[nodiscard]] std::optional<Usager> trouver(const std::string& identifiant) const {
        const auto it = std::find_if(usagers_.begin(), usagers_.end(),
                                     [&](const Usager& u) {
                                         return u.identifiant == identifiant;
                                     });
        if (it == usagers_.end()) {
            return std::nullopt;
        }
        return *it;
    }

    [[nodiscard]] const std::vector<Usager>& usagers() const { return usagers_; }

private:
    void ajouterUsager(Usager usager) {
        if (trouver(usager.identifiant).has_value()) {
            throw ErreurBibliotheque{"usager deja dans l'annuaire : "
                                     + usager.identifiant};
        }
        usagers_.push_back(std::move(usager));
    }

    std::vector<Usager> usagers_;
    int nombreEnseignants_ = 0;
};

} // namespace uin::bibliotheque
