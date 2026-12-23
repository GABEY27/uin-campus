#include "uincampus/etudiant.hpp"
#include "uincampus/calculs.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite) : identite_(std::move(identite)) {
    if (identite_.matricule.empty()) {
        throw std::invalid_argument("Le matricule ne doit pas etre vide");
    }
    if (identite_.nom.empty()) {
        throw std::invalid_argument("Le nom ne doit pas etre vide");
    }
    if (identite_.prenom.empty()) {
        throw std::invalid_argument("Le prenom ne doit pas etre vide");
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
    for (const auto& r : resultats) {
               enregistrerResultat(r.ue, r.note);
    }
}

const std::string& Etudiant::matricule() const { return identite_.matricule; }
const std::string& Etudiant::nom() const { return identite_.nom; }
const std::string& Etudiant::prenom() const { return identite_.prenom; }

std::string Etudiant::nomComplet() const {
    return identite_.prenom + " " + identite_.nom;
}

void Etudiant::enregistrerResultat(UE ue, Note note) {
    for (auto& r : resultats_) {
        if (r.ue == ue) {
            r.ue = std::move(ue);
            r.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{std::move(ue), note});
}

const std::vector<ResultatUE>& Etudiant::resultats() const { return resultats_; }
bool Etudiant::aDesResultats() const { return !resultats_.empty(); }

double Etudiant::moyenne() const {
    if (resultats_.empty()) return 0.0;
    std::vector<double> notes;
    std::vector<double> coeffs;
    for (const auto& r : resultats_) {
        notes.push_back(r.note.valeur());
        coeffs.push_back(r.ue.coefficient());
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

Mention Etudiant::mention() const { return mentionPour(moyenne()); }

} // namespace uin