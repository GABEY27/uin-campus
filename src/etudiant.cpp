#include "uincampus/etudiant.hpp"
#include "uincampus/calculs.hpp"

#include <algorithm>
#include <stdexcept>

namespace uin {

Etudiant::Etudiant(std::string matricule, std::string nom, std::string prenom)
    : matricule_(std::move(matricule)),
      nom_(std::move(nom)),
      prenom_(std::move(prenom)) {
    if (matricule_.empty()) {
        throw std::invalid_argument("Le matricule ne doit pas etre vide");
    }
    if (nom_.empty()) {
        throw std::invalid_argument("Le nom ne doit pas etre vide");
    }
    if (prenom_.empty()) {
        throw std::invalid_argument("Le prenom ne doit pas etre vide");
    }
}

const std::string& Etudiant::matricule() const { return matricule_; }
const std::string& Etudiant::nom() const { return nom_; }
const std::string& Etudiant::prenom() const { return prenom_; }

std::string Etudiant::nomComplet() const {
    return prenom_ + " " + nom_;
}

void Etudiant::enregistrerResultat(UE ue, Note note) {
    // Si le code existe déjà -> on remplace la note (pas de doublon)
    for (auto& r : resultats_) {
        if (r.ue == ue) {
            r.note = note;
            return;
        }
    }
    // Sinon on ajoute
    resultats_.push_back(ResultatUE{std::move(ue), note});
}

const std::vector<ResultatUE>& Etudiant::resultats() const {
    return resultats_;
}

bool Etudiant::aDesResultats() const {
    return !resultats_.empty();
}

double Etudiant::moyenne() const {
    if (resultats_.empty()) return 0.0;
    std::vector<double> notes;
    std::vector<double> coeffs;
    for (const auto& r : resultats_) {
        notes.push_back(r.note.valeur());
        coeffs.push_back(static_cast<double>(r.ue.coefficient()));
    }
    return uin::moyenne(notes, coeffs);
}

int Etudiant::creditsInscrits() const {
    int total = 0;
    for (const auto& r : resultats_) total += r.ue.credits();
    return total;
}

int Etudiant::creditsObtenus() const {
    int total = 0;
    for (const auto& r : resultats_) {
        if (r.note.estValidee()) total += r.ue.credits();
    }
    return total;
}

Mention Etudiant::mention() const {
    return mentionPour(moyenne());
}

} // namespace uin