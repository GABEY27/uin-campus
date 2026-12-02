#include "uincampus/regles.hpp"

namespace uin {

Mention mentionPour(double moyenne) {
    if (moyenne < seuilsMentions[0]) return Mention::Ajourne;
    if (moyenne < seuilsMentions[1]) return Mention::Passable;
    if (moyenne < seuilsMentions[2]) return Mention::AssezBien;
    if (moyenne < seuilsMentions[3]) return Mention::Bien;
    return Mention::TresBien;
}

std::string_view libelle(Mention mention) {
    switch (mention) {
        case Mention::Ajourne: return "Ajourne";
        case Mention::Passable: return "Passable";
        case Mention::AssezBien: return "Assez Bien";
        case Mention::Bien: return "Bien";
        case Mention::TresBien: return "Tres Bien";
    }
    return "Inconnu";
}

} // namespace uin
