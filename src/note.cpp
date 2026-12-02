#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"

#include <stdexcept>

namespace uin {

Note::Note(double valeur) : valeur_(valeur) {
    if (!estNoteValide(valeur)) {
        throw std::invalid_argument("La note doit etre entre 0 et 20");
    }
}

double Note::valeur() const {
    return valeur_;
}

bool Note::estValidee() const {
    return valeur_ >= seuilValidation;
}

} // namespace uin
