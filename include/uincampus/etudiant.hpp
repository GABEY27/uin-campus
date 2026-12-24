#pragma once
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <compare>
#include <initializer_list>
#include <ostream>
#include <string>
#include <vector>

namespace uin {

struct ResultatUE {
    UE ue;
    Note note;
};

class Etudiant {
public:
    struct Identite {
        Matricule matricule;
        std::string nom;
        std::string prenom;
    };

    explicit Etudiant(Identite identite);
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] const Matricule& matricule() const;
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

    // Identité = matricule uniquement.
    [[nodiscard]] bool operator==(const Etudiant& autre) const {
        return identite_.matricule == autre.identite_.matricule;
    }
    [[nodiscard]] auto operator<=>(const Etudiant& autre) const {
        return identite_.matricule <=> autre.identite_.matricule;
    }

    friend std::ostream& operator<<(std::ostream& os, const Etudiant& etudiant) {
        return os << etudiant.identite_.matricule << " - "
                  << etudiant.identite_.nom << ' ' << etudiant.identite_.prenom;
    }

private:
    Identite identite_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin