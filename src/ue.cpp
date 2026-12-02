#include "uincampus/ue.hpp"

#include <stdexcept>

namespace uin {

UE::UE(std::string code, std::string intitule, int coefficient, int credits)
    : code_(std::move(code)),
      intitule_(std::move(intitule)),
      coefficient_(coefficient),
      credits_(credits) {
    if (code_.empty()) {
        throw std::invalid_argument("Le code de l'UE ne doit pas etre vide");
    }
    if (intitule_.empty()) {
        throw std::invalid_argument("L'intitule de l'UE ne doit pas etre vide");
    }
    if (coefficient < 1 || coefficient > 10) {
        throw std::invalid_argument("Le coefficient doit etre entre 1 et 10");
    }
    if (credits < 1 || credits > 30) {
        throw std::invalid_argument("Les credits doivent etre entre 1 et 30");
    }
}

const std::string& UE::code() const { return code_; }
const std::string& UE::intitule() const { return intitule_; }
int UE::coefficient() const { return coefficient_; }
int UE::credits() const { return credits_; }

bool UE::operator==(const UE& autre) const {
    return code_ == autre.code_;
}

} // namespace uin