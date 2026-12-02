#include "uincampus/calculs.hpp"

#include <algorithm>
#include <cmath>
#include <numeric>

namespace uin {

double somme(std::span<const double> valeurs) {
    return std::accumulate(valeurs.begin(), valeurs.end(), 0.0);
}

double moyenne(std::span<const double> notes) {
    if (notes.empty()) return 0.0;
    return somme(notes) / static_cast<double>(notes.size());
}

double moyenne(std::span<const double> notes, std::span<const double> coefficients) {
    if (notes.empty()) return 0.0;
    double total = 0.0;
    double totalCoeff = 0.0;
    for (std::size_t i = 0; i < notes.size(); ++i) {
        total += notes[i] * coefficients[i];
        totalCoeff += coefficients[i];
    }
    if (totalCoeff == 0.0) return 0.0;
    return total / totalCoeff;
}

Statistiques calculerStatistiques(std::span<const double> notes) {
    if (notes.empty()) return {};
    auto [minIt, maxIt] = std::minmax_element(notes.begin(), notes.end());
    double moy = moyenne(notes);
    double variance = 0.0;
    for (double n : notes) {
        variance += (n - moy) * (n - moy);
    }
    variance /= static_cast<double>(notes.size());
    return {*minIt, *maxIt, moy, std::sqrt(variance)};
}

int compterValidees(std::span<const double> notes, double seuil) {
    int count = 0;
    for (double n : notes) {
        if (n >= seuil) ++count;
    }
    return count;
}

double arrondir(double valeur, int decimales) {
    double facteur = std::pow(10.0, decimales);
    return std::round(valeur * facteur) / facteur;
}

} // namespace uin