#include "uincampus/personne.hpp"

#include <stdexcept>
#include <type_traits>
#include <utility>

namespace uin {

static_assert(std::is_abstract_v<Personne>);
static_assert(std::has_virtual_destructor_v<Personne>);
static_assert(!std::is_copy_constructible_v<Personne>);

Personne::Personne(EtatCivil etatCivil) : etatCivil_(std::move(etatCivil)) {
    verifierNonVide(etatCivil_.nom, "nom");
    verifierNonVide(etatCivil_.prenom, "prenom");
}

void Personne::verifierNonVide(std::string_view valeur, std::string_view champ) {
    if (valeur.empty()) {
        throw std::invalid_argument("Le champ " + std::string{champ} + " ne doit pas etre vide");
    }
}

const std::string& Personne::nom() const { return etatCivil_.nom; }
const std::string& Personne::prenom() const { return etatCivil_.prenom; }

std::string Personne::nomComplet() const {
    return etatCivil_.prenom + " " + etatCivil_.nom;
}

} // namespace uin