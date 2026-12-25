#pragma once
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <compare>
#include <initializer_list>
#include <memory>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

struct ResultatUE {
    std::shared_ptr<const UE> ue;
    Note note;
};

class Etudiant : public Personne {
public:
    struct Identite {
        Matricule matricule;
        std::string nom;
        std::string prenom;
    };

    explicit Etudiant(Identite identite);
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] std::string_view statut() const override { return "Etudiant"; }
    [[nodiscard]] const Matricule& matricule() const;

    // L'UE est partagee avec le programme du semestre, pas copiee.
    void enregistrerResultat(std::shared_ptr<const UE> ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const;
    [[nodiscard]] bool aDesResultats() const;
    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] Mention mention() const;

    [[nodiscard]] bool operator==(const Etudiant& autre) const {
        return matricule_ == autre.matricule_;
    }
    [[nodiscard]] auto operator<=>(const Etudiant& autre) const {
        return matricule_ <=> autre.matricule_;
    }

    friend std::ostream& operator<<(std::ostream& os, const Etudiant& etudiant) {
        return os << etudiant.matricule_ << " - "
                  << etudiant.nom() << ' ' << etudiant.prenom();
    }

private:
    Matricule matricule_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin