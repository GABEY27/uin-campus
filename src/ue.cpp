#include "uincampus/ue.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

UE::UE(std::string code, std::string intitule, int credits, double coefficient)
    : code_(std::move(code)),
      intitule_(std::move(intitule)),
      credits_(credits),
      coefficient_(coefficient) {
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
    : UE(std::move(code), std::move(intitule), credits, static_cast<double>(credits)) {}

const std::string& UE::code() const { return code_; }
const std::string& UE::intitule() const { return intitule_; }
int UE::credits() const { return credits_; }
double UE::coefficient() const { return coefficient_; }

bool UE::operator==(const UE& autre) const {
    return code_ == autre.code_;
}

} // namespace uin