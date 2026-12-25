#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

UE::UE(std::string code, std::string intitule, int credits, double coefficient,
       std::unique_ptr<ModeEvaluation> mode)
    : code_{std::move(code)},
      intitule_{std::move(intitule)},
      credits_{credits},
      coefficient_{coefficient},
      mode_{std::move(mode)} {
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
    if (!mode_) {
        throw std::invalid_argument("Le mode d'evaluation ne doit pas etre nul");
    }
}

UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : UE{std::move(code), std::move(intitule), credits, coefficient,
         std::make_unique<ExamenSeul>()} {}

UE::UE(std::string code, std::string intitule, int credits)
    : UE{std::move(code), std::move(intitule), credits,
         static_cast<double>(credits)} {}

UE::UE(const UE& autre)
    : code_{autre.code_},
      intitule_{autre.intitule_},
      credits_{autre.credits_},
      coefficient_{autre.coefficient_},
      mode_{autre.mode_->cloner()} {}

UE& UE::operator=(const UE& autre) {
    if (this != &autre) {
        code_ = autre.code_;
        intitule_ = autre.intitule_;
        credits_ = autre.credits_;
        coefficient_ = autre.coefficient_;
        mode_ = autre.mode_->cloner();
    }
    return *this;
}

const std::string& UE::code() const { return code_; }
const std::string& UE::intitule() const { return intitule_; }
int UE::credits() const { return credits_; }
double UE::coefficient() const { return coefficient_; }
const ModeEvaluation& UE::mode() const { return *mode_; }

Note UE::calculerNote(std::span<const Note> epreuves) const {
    return mode_->calculerNote(epreuves);
}

bool UE::operator==(const UE& autre) const {
    return code_ == autre.code_;
}

} // namespace uin