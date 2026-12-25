#include "uincampus/enseignant.hpp"

#include <utility>

namespace uin {

std::string_view libelle(Grade grade) {
    switch (grade) {
        case Grade::Assistant: return "Assistant";
        case Grade::MaitreAssistant: return "Maitre-Assistant";
        case Grade::MaitreDeConferences: return "Maitre de Conferences";
        case Grade::Professeur: return "Professeur";
    }
    return "Inconnu";
}

std::string_view titre(Grade grade) {
    switch (grade) {
        case Grade::Assistant: return "M.";
        case Grade::MaitreAssistant: return "Dr";
        case Grade::MaitreDeConferences: return "Dr";
        case Grade::Professeur: return "Pr";
    }
    return "";
}

Enseignant::Enseignant(EtatCivil etatCivil, Grade grade, std::string departement)
    : Personne{std::move(etatCivil)},
      grade_{grade},
      departement_{std::move(departement)} {
    verifierNonVide(departement_, "departement");
}

Grade Enseignant::grade() const { return grade_; }
const std::string& Enseignant::departement() const { return departement_; }
const std::vector<UE>& Enseignant::ues() const { return ues_; }

std::string Enseignant::nomComplet() const {
    return std::string{titre(grade_)} + " " + Personne::nomComplet();
}

void Enseignant::attribuerUE(UE ue) {
    for (auto& existante : ues_) {
        if (existante == ue) {
            existante = std::move(ue);
            return;
        }
    }
    ues_.push_back(std::move(ue));
}

} // namespace uin