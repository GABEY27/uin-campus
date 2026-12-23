#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"

#include <stdexcept>

namespace uin {

Note::Note(double valeur) : valeur_(valeur) {
    if (!estNoteValide(valeur)) {
        throw std::invalid_argument("La note doit etre entre 0 et 20");
    }
}

Note Note::depuisBareme(double points, double bareme) {
    if (bareme <= 0.0) {
        throw std::invalid_argument("Le bareme doit etre strictement positif");
    }
    if (points < 0.0 || points > bareme) {
        throw std::invalid_argument("Les points doivent etre entre 0 et le bareme");
    }
    return Note{points / bareme * noteMax};
}

double Note::valeur() const {
    return valeur_;
}

bool Note::estValidee() const {
    return valeur_ >= seuilValidation;
}

} // namespace uin