#include "uincampus/note.hpp"
#include <stdexcept>

namespace uin {

Note Note::depuisBareme(double points, double bareme) {
    if (bareme <= 0.0) {
        throw std::invalid_argument("Le bareme doit etre strictement positif");
    }
    if (points < 0.0 || points > bareme) {
        throw std::invalid_argument("Les points doivent etre entre 0 et le bareme");
    }
    return Note{points / bareme * noteMax};
}

} // namespace uin