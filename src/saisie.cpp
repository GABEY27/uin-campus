#include "uincampus/saisie.hpp"

#include "uincampus/erreurs.hpp"
#include "uincampus/regles.hpp"

#include <charconv>
#include <iostream>
#include <optional>
#include <print>
#include <string_view>
#include <system_error>

namespace uin {
namespace {

// nullopt = fin d'entree. C'est l'appelant qui decide quoi en faire.
std::optional<std::string> lireLigne(const std::string& invite) {
    std::print("{}", invite);
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        return std::nullopt;
    }
    return ligne;
}

std::string ligneOuInterruption(const std::string& invite) {
    auto ligne = lireLigne(invite);
    if (!ligne) {
        throw SaisieInterrompue{};
    }
    return *ligne;
}

std::optional<double> analyserDouble(std::string_view texte) {
    double valeur{};
    const char* debut = texte.data();
    const char* fin = debut + texte.size();
    auto [ptr, ec] = std::from_chars(debut, fin, valeur);
    if (ec != std::errc{} || ptr != fin) {
        return std::nullopt;
    }
    return valeur;
}

std::optional<int> analyserEntier(std::string_view texte) {
    int valeur{};
    const char* debut = texte.data();
    const char* fin = debut + texte.size();
    auto [ptr, ec] = std::from_chars(debut, fin, valeur);
    if (ec != std::errc{} || ptr != fin) {
        return std::nullopt;
    }
    return valeur;
}

} // namespace

int lireEntier(const std::string& invite, int min, int max) {
    while (true) {
        std::string ligne = ligneOuInterruption(invite);
        if (auto valeur = analyserEntier(ligne)) {
            if (*valeur >= min && *valeur <= max) return *valeur;
            std::println("Valeur hors intervalle [{}, {}]. Reessayez.", min, max);
        } else {
            std::println("Entree invalide. Reessayez.");
        }
    }
}

double lireDouble(const std::string& invite, double min, double max) {
    while (true) {
        std::string ligne = ligneOuInterruption(invite);
        if (auto valeur = analyserDouble(ligne)) {
            if (*valeur >= min && *valeur <= max) return *valeur;
            std::println("Valeur hors intervalle. Reessayez.");
        } else {
            std::println("Entree invalide. Reessayez.");
        }
    }
}

std::string lireTexteNonVide(const std::string& invite) {
    while (true) {
        std::string ligne = ligneOuInterruption(invite);
        if (!ligne.empty()) return ligne;
        std::println("Texte vide. Reessayez.");
    }
}

Note lireNote(const std::string& invite) {
    while (true) {
        std::string ligne = ligneOuInterruption(invite);
        auto valeur = analyserDouble(ligne);
        if (!valeur) {
            std::println("Entree invalide. Reessayez.");
            continue;
        }
        auto note = Note::essayer(*valeur);
        if (note) return *note;
        std::println("Refusee : {}. Reessayez.", note.error());
    }
}

std::string lireTexte(const std::string& invite) {
    return ligneOuInterruption(invite);
}

} // namespace uin