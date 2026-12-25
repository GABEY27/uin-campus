#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {
namespace {

// Mode par defaut, unique, partage par toutes les UE sans mode explicite.
const std::shared_ptr<const ModeEvaluation>& examenSeulParDefaut() {
    static const std::shared_ptr<const ModeEvaluation> mode =
        std::make_shared<const ExamenSeul>();
    return mode;
}

} // namespace

UE::UE(std::string code, std::string intitule, int credits, double coefficient,
       std::shared_ptr<const ModeEvaluation> mode)
    : code_{std::move(code)},
      intitule_{std::move(intitule)},
      credits_{credits},
      coefficient_{coefficient},
      mode_{mode ? std::move(mode) : examenSeulParDefaut()} {
    if (code_.empty()) {
        throw std::invalid_argument("Le code de l'UE ne doit pas etre vide");
    }
    if (intitule_.empty()) {
        throw std::invalid_argument("L'intitule de l'UE ne doit pas etre vide");
    }
    if (credits_ <= 0) {
        throw std::invalid_argument("Les credits doivent etre strictement positifs");
    }
    if (coefficient_ <= 0.0) {
        throw std::invalid_argument("Le coefficient doit etre strictement positif");
    }
}

UE::UE(std::string code, std::string intitule, int credits)
    : UE{std::move(code), std::move(intitule), credits,
         static_cast<double>(credits)} {}

} // namespace uin