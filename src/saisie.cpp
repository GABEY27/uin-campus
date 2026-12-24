#include "uincampus/saisie.hpp"
#include "uincampus/regles.hpp"
#include <iostream>
#include <limits>
#include <print>

namespace uin {

namespace {
void viderLigne() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
} // namespace

int lireEntier(const std::string& invite, int min, int max) {
    while (true) {
        std::cout << invite;
        int valeur{};
        if (std::cin >> valeur) {
            viderLigne();
            if (valeur >= min && valeur <= max) return valeur;
            std::cout << "Valeur hors intervalle [" << min << ", " << max << "]. Reessayez.\n";
        } else {
            if (std::cin.eof()) throw std::runtime_error("Fin de saisie (Ctrl+D)");
            std::cin.clear();
            viderLigne();
            std::cout << "Entree invalide. Reessayez.\n";
        }
    }
}

double lireDouble(const std::string& invite, double min, double max) {
    while (true) {
        std::cout << invite;
        double valeur{};
        if (std::cin >> valeur) {
            viderLigne();
            if (valeur >= min && valeur <= max) return valeur;
            std::cout << "Valeur hors intervalle. Reessayez.\n";
        } else {
            if (std::cin.eof()) throw std::runtime_error("Fin de saisie (Ctrl+D)");
            std::cin.clear();
            viderLigne();
            std::cout << "Entree invalide. Reessayez.\n";
        }
    }
}

std::string lireTexteNonVide(const std::string& invite) {
    while (true) {
        std::cout << invite;
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            throw std::runtime_error("Fin de saisie (Ctrl+D)");
        }
        if (!ligne.empty()) return ligne;
        std::cout << "Texte vide. Reessayez.\n";
    }
}
Note lireNote(const std::string& invite) {
    double v = lireDouble(invite, noteMin, noteMax);
    return Note{v};
}

std::string lireTexte(const std::string& invite) {
    std::print("{}", invite);
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        throw std::runtime_error("Fin de saisie inattendue");
    }
    return ligne;
}

} // namespace uin