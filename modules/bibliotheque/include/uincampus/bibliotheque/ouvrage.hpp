#pragma once

#include <string>
#include <utility>

#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"

namespace uin::bibliotheque {

// Un ouvrage du catalogue (BIB-01) : l'oeuvre, pas l'objet physique.
// Un meme ouvrage peut exister en plusieurs exemplaires.
// Invariants : isbn, titre et auteur jamais vides, annee plausible.
class Ouvrage {
public:
    Ouvrage(std::string isbn, std::string titre, std::string auteur, int annee)
        : isbn_{std::move(isbn)}, titre_{std::move(titre)},
          auteur_{std::move(auteur)}, annee_{annee} {
        if (isbn_.empty() || titre_.empty() || auteur_.empty()) {
            throw ErreurBibliotheque{"ouvrage incomplet : isbn, titre et auteur obligatoires"};
        }
        if (annee_ < 1450 || annee_ > 2100) {
            throw ErreurBibliotheque{"annee de publication invalide"};
        }
    }

    [[nodiscard]] const std::string& isbn() const noexcept { return isbn_; }
    [[nodiscard]] const std::string& titre() const noexcept { return titre_; }
    [[nodiscard]] const std::string& auteur() const noexcept { return auteur_; }
    [[nodiscard]] int annee() const noexcept { return annee_; }

    bool operator==(const Ouvrage& autre) const { return isbn_ == autre.isbn_; }

private:
    std::string isbn_;
    std::string titre_;
    std::string auteur_;
    int annee_;
};

} // namespace uin::bibliotheque
