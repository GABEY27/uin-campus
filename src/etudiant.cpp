#include "uincampus/etudiant.hpp"

#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : Personne{EtatCivil{.nom = identite.nom, .prenom = identite.prenom}},
      matricule_{std::move(identite.matricule)} {}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant{std::move(identite)} {
    for (const auto& r : resultats) {
        enregistrerResultat(r.ue, r.note);
    }
}

const Matricule& Etudiant::matricule() const { return matricule_; }

void Etudiant::enregistrerResultat(std::shared_ptr<const UE> ue, Note note) {
    if (!ue) {
        throw std::invalid_argument("L'UE du resultat ne doit pas etre nulle");
    }
    for (auto& r : resultats_) {
        if (r.ue->code() == ue->code()) {
            r.ue = std::move(ue);
            r.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{std::move(ue), note});
}

const std::vector<ResultatUE>& Etudiant::resultats() const { return resultats_; }

bool Etudiant::aDesResultats() const { return !resultats_.empty(); }

double Etudiant::moyenne() const {
    double total = 0.0;
    double coefficients = 0.0;
    for (const auto& r : resultats_) {
        total += r.note.valeur() * r.ue->coefficient();
        coefficients += r.ue->coefficient();
    }
    if (coefficients == 0.0) return 0.0;
    return total / coefficients;
}

int Etudiant::creditsInscrits() const {
    int total = 0;
    for (const auto& r : resultats_) total += r.ue->credits();
    return total;
}

int Etudiant::creditsObtenus() const {
    int total = 0;
    for (const auto& r : resultats_) {
        if (r.note.estValidee()) total += r.ue->credits();
    }
    return total;
}

Mention Etudiant::mention() const { return mentionPour(moyenne()); }

} // namespace uin