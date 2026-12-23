#include "uincampus/promotion.hpp"

#include <algorithm>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace uin {

// Règle du zéro : les déplacements générés doivent être noexcept,
// sinon vector recopierait tout à chaque réallocation.
static_assert(std::is_nothrow_move_constructible_v<Note>);
static_assert(std::is_nothrow_move_constructible_v<UE>);
static_assert(std::is_nothrow_move_constructible_v<Etudiant>);

Promotion::Promotion(std::string nom, int annee)
    : nom_(std::move(nom)), annee_(annee) {
    if (nom_.empty()) {
        throw std::invalid_argument("Le nom de la promotion ne doit pas etre vide");
    }
    if (annee_ <= 0) {
        throw std::invalid_argument("L'annee doit etre strictement positive");
    }
}

const std::string& Promotion::nom() const { return nom_; }
int Promotion::annee() const { return annee_; }
std::size_t Promotion::taille() const { return etudiants_.size(); }
const std::vector<Etudiant>& Promotion::etudiants() const { return etudiants_; }

void Promotion::inscrire(Etudiant etudiant) {
    if (chercher(etudiant.matricule()) != nullptr) {
        return;
    }
    etudiants_.push_back(std::move(etudiant));
}

const Etudiant* Promotion::chercher(const std::string& matricule) const {
    for (const auto& e : etudiants_) {
        if (e.matricule() == matricule) return &e;
    }
    return nullptr;
}

Etudiant* Promotion::chercher(const std::string& matricule) {
    for (auto& e : etudiants_) {
        if (e.matricule() == matricule) return &e;
    }
    return nullptr;
}

bool Promotion::retirer(const std::string& matricule) {
    for (std::size_t i = 0; i < etudiants_.size(); ++i) {
        if (etudiants_[i].matricule() == matricule) {
            etudiants_[i] = std::move(etudiants_.back());
            etudiants_.pop_back();
            return true;
        }
    }
    return false;
}

std::vector<const Etudiant*> Promotion::classement() const {
    std::vector<const Etudiant*> ordre;
    ordre.reserve(etudiants_.size());
    for (const auto& e : etudiants_) ordre.push_back(&e);
    std::stable_sort(ordre.begin(), ordre.end(),
                     [](const Etudiant* a, const Etudiant* b) {
                         return a->moyenne() > b->moyenne();
                     });
    return ordre;
}

} // namespace uin