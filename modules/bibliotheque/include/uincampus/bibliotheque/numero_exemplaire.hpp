#pragma once

#include <compare>
#include <format>
#include <ostream>
#include <string>
#include <utility>

#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"

namespace uin::bibliotheque {

// Objet valeur (ET-13) : le numero d'inventaire d'un exemplaire,
// par exemple EX-001. Invariant : jamais vide, sans espace ni ';'
// (il doit tenir dans un export CSV).
class NumeroExemplaire {
public:
    explicit NumeroExemplaire(std::string valeur) : valeur_{std::move(valeur)} {
        if (valeur_.empty()
            || valeur_.find_first_of(" \t;") != std::string::npos) {
            throw ErreurBibliotheque{"numero d'exemplaire invalide : '" + valeur_
                                     + "'"};
        }
    }

    [[nodiscard]] const std::string& valeur() const noexcept { return valeur_; }

    bool operator==(const NumeroExemplaire&) const = default;
    auto operator<=>(const NumeroExemplaire&) const = default;

    friend std::ostream& operator<<(std::ostream& flux,
                                    const NumeroExemplaire& numero) {
        return flux << numero.valeur_;
    }

private:
    std::string valeur_;
};

} // namespace uin::bibliotheque

template <>
struct std::formatter<uin::bibliotheque::NumeroExemplaire>
    : std::formatter<std::string> {
    auto format(const uin::bibliotheque::NumeroExemplaire& numero,
                std::format_context& contexte) const {
        return std::formatter<std::string>::format(numero.valeur(), contexte);
    }
};
