#include "uincampus/mode_evaluation.hpp"

#include <stdexcept>
#include <string>

namespace uin {

void ModeEvaluation::verifierNombre(std::span<const Note> epreuves, std::size_t attendu) {
    if (epreuves.size() != attendu) {
        throw std::invalid_argument(
            "Nombre d'epreuves incorrect : " + std::to_string(epreuves.size()) +
            " recue(s), " + std::to_string(attendu) + " attendue(s)");
    }
}

Note ModeEvaluation::calculerNote(std::span<const Note> epreuves) const {
    if (epreuves.empty()) {
        throw std::invalid_argument("Aucune epreuve fournie");
    }
    return calculer(epreuves);
}

Note ExamenSeul::calculer(std::span<const Note> epreuves) const {
    verifierNombre(epreuves, 1);
    return epreuves[0];
}

ControleContinuEtExamen::ControleContinuEtExamen(double poidsControleContinu)
    : poidsControleContinu_{poidsControleContinu} {
    if (poidsControleContinu < 0.0 || poidsControleContinu > 1.0) {
        throw std::invalid_argument("Le poids du controle continu doit etre entre 0 et 1");
    }
}

Note ControleContinuEtExamen::calculer(std::span<const Note> epreuves) const {
    verifierNombre(epreuves, 2);
    double valeur = poidsControleContinu_ * epreuves[0].valeur()
                  + (1.0 - poidsControleContinu_) * epreuves[1].valeur();
    return Note{valeur};
}

MoyenneDesDevoirs::MoyenneDesDevoirs(std::size_t nombreDevoirs)
    : nombreDevoirs_{nombreDevoirs} {
    if (nombreDevoirs == 0) {
        throw std::invalid_argument("Il faut au moins un devoir");
    }
}

std::vector<std::string> MoyenneDesDevoirs::nomsEpreuves() const {
    std::vector<std::string> noms;
    for (std::size_t i = 0; i < nombreDevoirs_; ++i) {
        noms.push_back("Devoir " + std::to_string(i + 1));
    }
    return noms;
}

Note MoyenneDesDevoirs::calculer(std::span<const Note> epreuves) const {
    verifierNombre(epreuves, nombreDevoirs_);
    double total = 0.0;
    for (const Note& note : epreuves) {
        total += note.valeur();
    }
    return Note{total / static_cast<double>(epreuves.size())};
}
std::unique_ptr<ModeEvaluation> creerModeEvaluation(
    const ParametresEvaluation& parametres) {
    switch (parametres.type) {
        case TypeEvaluation::ExamenSeul:
            return std::make_unique<ExamenSeul>();
        case TypeEvaluation::ControleContinuEtExamen:
            return std::make_unique<ControleContinuEtExamen>(
                parametres.poidsControleContinu);
        case TypeEvaluation::MoyenneDesDevoirs:
            if (parametres.nombreDevoirs < 1) {
                throw std::invalid_argument("Nombre de devoirs invalide");
            }
            return std::make_unique<MoyenneDesDevoirs>(
                static_cast<std::size_t>(parametres.nombreDevoirs));
    }
    throw std::invalid_argument("Type d'evaluation inconnu");
}
} // namespace uin