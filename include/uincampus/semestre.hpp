#pragma once
#include "uincampus/ue.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

// Le semestre possede le programme : des UE immuables, partagees
// avec les resultats des etudiants et les enseignants.
class Semestre {
public:
    Semestre(std::string nom, int numero);

    // Ajoute une UE au programme et renvoie le pointeur partage.
    // Leve invalid_argument si le code existe deja.
    std::shared_ptr<const UE> ajouterUE(UE ue);

    [[nodiscard]] const std::string& nom() const { return nom_; }
    [[nodiscard]] int numero() const { return numero_; }
    [[nodiscard]] const std::vector<std::shared_ptr<const UE>>& ues() const {
        return ues_;
    }
    [[nodiscard]] std::shared_ptr<const UE> chercher(std::string_view code) const;
    [[nodiscard]] int totalCredits() const;

private:
    std::string nom_;
    int numero_;
    std::vector<std::shared_ptr<const UE>> ues_;
};

} // namespace uin