#pragma once

#include "uincampus/erreurs.hpp"

namespace uin::bibliotheque {

// Erreur metier du module bibliotheque : regle d'emprunt violee,
// exemplaire deja sorti, quota atteint, usager suspendu...
// Derive de uin::ErreurUIN pour etre attrapee avec les erreurs du socle.
class ErreurBibliotheque : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

} // namespace uin::bibliotheque
