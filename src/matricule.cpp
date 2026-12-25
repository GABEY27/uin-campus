#include "uincampus/matricule.hpp"

#include "uincampus/erreurs.hpp"

#include <cctype>
#include <format>
#include <stdexcept>
#include <utility>

namespace uin {

Matricule::Matricule(std::string valeur) : valeur_(std::move(valeur)) {
    if (!estValide(valeur_)) {
        throw std::invalid_argument("Matricule invalide, format attendu : UIN-AAAA-NNN");
    }
}

const std::string& Matricule::valeur() const { return valeur_; }

bool Matricule::estValide(std::string_view texte) {
    // UIN-AAAA-NNN = 12 caracteres
    if (texte.size() != 12) return false;
    if (!texte.starts_with(prefixe)) return false;
    if (texte[3] != '-' || texte[8] != '-') return false;
    for (std::size_t i = 4; i < 8; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(texte[i]))) return false;
    }
    for (std::size_t i = 9; i < 12; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(texte[i]))) return false;
    }
    return true;
}

Matricule::Generateur::Generateur(int annee) : Generateur{annee, 0} {}

Matricule::Generateur::Generateur(int annee, int dernierNumero)
    : annee_{annee}, compteur_{dernierNumero} {
    if (annee_ <= 0) {
        throw std::invalid_argument("L'annee du generateur doit etre positive");
    }
    if (compteur_ < 0 || compteur_ > 999) {
        throw std::invalid_argument("Dernier numero de matricule invalide");
    }
}

Matricule Matricule::Generateur::prochain() {
    ++compteur_;
    if (compteur_ > 999) {
        throw CapaciteAtteinte{"Plus de matricules disponibles pour cette annee"};
    }
    return Matricule{std::format("{}-{:04d}-{:03d}", prefixe, annee_, compteur_)};
}

} // namespace uin