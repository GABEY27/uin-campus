#include "uincampus/semestre.hpp"

#include "uincampus/erreurs.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin {

Semestre::Semestre(std::string nom, int numero)
    : nom_{std::move(nom)}, numero_{numero} {
    if (nom_.empty()) {
        throw std::invalid_argument("Le nom du semestre ne doit pas etre vide");
    }
    if (numero_ < 1 || numero_ > 10) {
        throw std::invalid_argument("Le numero de semestre doit etre entre 1 et 10");
    }
}

std::shared_ptr<const UE> Semestre::ajouterUE(UE ue) {
    if (chercher(ue.code()) != nullptr) {
        throw ConflitDonnees{"UE deja presente au programme : " + ue.code()};
    }
    auto partagee = std::make_shared<const UE>(std::move(ue));
    ues_.push_back(partagee);
    return partagee;
}

std::shared_ptr<const UE> Semestre::chercher(std::string_view code) const {
    auto it = std::find_if(ues_.begin(), ues_.end(),
        [code](const std::shared_ptr<const UE>& ue) { return ue->code() == code; });
    return it == ues_.end() ? nullptr : *it;
}

int Semestre::totalCredits() const {
    int total = 0;
    for (const auto& ue : ues_) {
        total += ue->credits();
    }
    return total;
}

} // namespace uin