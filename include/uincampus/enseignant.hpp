#pragma once
#include "uincampus/personne.hpp"
#include "uincampus/ue.hpp"

#include <string>
#include <string_view>
#include <vector>

namespace uin {

enum class Grade {
    Assistant,
    MaitreAssistant,
    MaitreDeConferences,
    Professeur
};

[[nodiscard]] std::string_view libelle(Grade grade);
[[nodiscard]] std::string_view titre(Grade grade);

class Enseignant : public Personne {
public:
    Enseignant(EtatCivil etatCivil, Grade grade, std::string departement);

    [[nodiscard]] Grade grade() const;
    [[nodiscard]] const std::string& departement() const;
    [[nodiscard]] const std::vector<UE>& ues() const;

    [[nodiscard]] std::string nomComplet() const override;
    [[nodiscard]] std::string_view statut() const override { return "Enseignant"; }

    void attribuerUE(UE ue);

private:
    Grade grade_;
    std::string departement_;
    std::vector<UE> ues_;
};

} // namespace uin