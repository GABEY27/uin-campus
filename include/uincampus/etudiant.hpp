#pragma once
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"

#include <initializer_list>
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

    // Délègue au constructeur ci-dessus, puis enregistre chaque résultat.
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] const Matricule& matricule() const;
    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] const std::string& prenom() const;
    [[nodiscard]] std::string nomComplet() const;

    // Paramètre puits : l'UE est déplacée dans le vecteur.
    void enregistrerResultat(UE ue, Note note);

    [[nodiscard]] const std::vector<ResultatUE>& resultats() const;
    [[nodiscard]] bool aDesResultats() const;
    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] Mention mention() const;

private:
    Identite identite_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin