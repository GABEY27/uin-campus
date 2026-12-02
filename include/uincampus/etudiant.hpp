#pragma once
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <string>
#include <vector>

namespace uin {

struct ResultatUE {
    UE ue;
    Note note;
};

class Etudiant {
public:
    Etudiant(std::string matricule, std::string nom, std::string prenom);

    [[nodiscard]] const std::string& matricule() const;
    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] const std::string& prenom() const;
    [[nodiscard]] std::string nomComplet() const;

    void enregistrerResultat(UE ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const;
    [[nodiscard]] bool aDesResultats() const;
    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] Mention mention() const;

private:
    std::string matricule_;
    std::string nom_;
    std::string prenom_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin