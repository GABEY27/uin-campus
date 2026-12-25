#include "uincampus/promotion.hpp"

#include "uincampus/erreurs.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace uin {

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
    if (etudiants_.size() >= effectifMax) {
        throw CapaciteAtteinte{"Effectif maximal atteint (" +
                               std::to_string(effectifMax) + " etudiants)"};
    }
    if (chercher(etudiant.matricule().valeur()) != nullptr) {
        throw ConflitDonnees{"Matricule deja inscrit : " +
                             etudiant.matricule().valeur()};
    }
    etudiants_.push_back(std::move(etudiant));
}

const Etudiant* Promotion::chercher(const std::string& matricule) const {
    for (const auto& e : etudiants_) {
        if (e.matricule().valeur() == matricule) return &e;
    }
    return nullptr;
}

Etudiant* Promotion::chercher(const std::string& matricule) {
    for (auto& e : etudiants_) {
        if (e.matricule().valeur() == matricule) return &e;
    }
    return nullptr;
}

bool Promotion::retirer(const std::string& matricule) {
    for (std::size_t i = 0; i < etudiants_.size(); ++i) {
        if (etudiants_[i].matricule().valeur() == matricule) {
            etudiants_[i] = std::move(etudiants_.back());
            etudiants_.pop_back();
            return true;
        }
    }
    return false;
}

std::vector<Promotion::LigneClassement> Promotion::classement() const {
    std::vector<const Etudiant*> ordre;
    ordre.reserve(etudiants_.size());
    for (const auto& e : etudiants_) ordre.push_back(&e);
    std::stable_sort(ordre.begin(), ordre.end(),
                     [](const Etudiant* a, const Etudiant* b) {
                         return a->moyenne() > b->moyenne();
                     });

    std::vector<LigneClassement> lignes;
    lignes.reserve(ordre.size());
    for (std::size_t i = 0; i < ordre.size(); ++i) {
        int rang = static_cast<int>(i) + 1;
        if (i > 0) {
            double ecart = std::abs(ordre[i]->moyenne() - ordre[i - 1]->moyenne());
            if (ecart < 0.005) {
                rang = lignes.back().rang;
            }
        }
        lignes.push_back(LigneClassement{rang, ordre[i]});
    }
    return lignes;
}

} // namespace uin