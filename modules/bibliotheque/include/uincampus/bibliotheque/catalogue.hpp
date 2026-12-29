#pragma once

#include <algorithm>
#include <cctype>
#include <optional>
#include <string>
#include <vector>

#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"
#include "uincampus/bibliotheque/numero_exemplaire.hpp"
#include "uincampus/bibliotheque/ouvrage.hpp"

namespace uin::bibliotheque {

// Un exemplaire physique : un numero d'inventaire, rattache a un ouvrage.
struct Exemplaire {
    NumeroExemplaire numero;
    std::string isbn;
};

// Le catalogue (BIB-01, BIB-05) : ouvrages, exemplaires, recherche.
// Invariants : un ISBN unique par ouvrage, un numero unique par
// exemplaire, tout exemplaire renvoie a un ouvrage connu.
class Catalogue {
public:
    void ajouterOuvrage(Ouvrage ouvrage) {
        if (trouverOuvrage(ouvrage.isbn()).has_value()) {
            throw ErreurBibliotheque{"ouvrage deja au catalogue : " + ouvrage.isbn()};
        }
        ouvrages_.push_back(std::move(ouvrage));
    }

    void ajouterExemplaire(NumeroExemplaire numero, const std::string& isbn) {
        if (!trouverOuvrage(isbn).has_value()) {
            throw ErreurBibliotheque{"exemplaire pour un ouvrage inconnu : " + isbn};
        }
        if (contientExemplaire(numero)) {
            throw ErreurBibliotheque{"numero d'exemplaire deja utilise : " + numero.valeur()};
        }
        exemplaires_.push_back(Exemplaire{std::move(numero), isbn});
    }

    [[nodiscard]] std::optional<Ouvrage> trouverOuvrage(const std::string& isbn) const {
        for (const Ouvrage& ouvrage : ouvrages_) {
            if (ouvrage.isbn() == isbn) return ouvrage;
        }
        return std::nullopt;
    }

    [[nodiscard]] bool contientExemplaire(const NumeroExemplaire& numero) const {
        return std::any_of(exemplaires_.begin(), exemplaires_.end(),
                           [&](const Exemplaire& e) { return e.numero == numero; });
    }

    // L'ouvrage derriere un numero d'exemplaire : le pont avec les emprunts.
    [[nodiscard]] std::optional<Ouvrage> ouvrageDe(const NumeroExemplaire& numero) const {
        for (const Exemplaire& exemplaire : exemplaires_) {
            if (exemplaire.numero == numero) return trouverOuvrage(exemplaire.isbn);
        }
        return std::nullopt;
    }

    [[nodiscard]] std::vector<NumeroExemplaire> exemplairesDe(const std::string& isbn) const {
        std::vector<NumeroExemplaire> resultat;
        for (const Exemplaire& exemplaire : exemplaires_) {
            if (exemplaire.isbn == isbn) resultat.push_back(exemplaire.numero);
        }
        return resultat;
    }

    // Recherche (BIB-05) : sous-chaine, insensible a la casse,
    // dans le titre ou l'auteur. Terme vide = tout le catalogue.
    [[nodiscard]] std::vector<Ouvrage> rechercher(const std::string& terme) const {
        std::vector<Ouvrage> resultat;
        for (const Ouvrage& ouvrage : ouvrages_) {
            if (contient(ouvrage.titre(), terme) || contient(ouvrage.auteur(), terme)) {
                resultat.push_back(ouvrage);
            }
        }
        return resultat;
    }

    [[nodiscard]] const std::vector<Ouvrage>& ouvrages() const noexcept { return ouvrages_; }
    [[nodiscard]] const std::vector<Exemplaire>& exemplaires() const noexcept { return exemplaires_; }

private:
    static std::string minuscules(std::string texte) {
        std::transform(texte.begin(), texte.end(), texte.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return texte;
    }
    static bool contient(const std::string& texte, const std::string& terme) {
        return minuscules(texte).find(minuscules(terme)) != std::string::npos;
    }

    std::vector<Ouvrage> ouvrages_;
    std::vector<Exemplaire> exemplaires_;
};

} // namespace uin::bibliotheque
