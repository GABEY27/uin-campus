#pragma once

#include <chrono>
#include <memory>

namespace uin::bibliotheque {

// Interface : les regles dependent du type d'usager (BIB-03).
// Patron Strategie : on change de regle sans modifier le code des emprunts.
class RegleEmprunt {
public:
    RegleEmprunt() = default;
    RegleEmprunt(const RegleEmprunt&) = delete;
    RegleEmprunt& operator=(const RegleEmprunt&) = delete;
    RegleEmprunt(RegleEmprunt&&) = delete;
    RegleEmprunt& operator=(RegleEmprunt&&) = delete;
    virtual ~RegleEmprunt() = default;

    // Nombre maximal d'ouvrages empruntes en meme temps.
    [[nodiscard]] virtual int quota() const noexcept = 0;

    // Duree d'un emprunt.
    [[nodiscard]] virtual std::chrono::days duree() const noexcept = 0;
};

class RegleEtudiant final : public RegleEmprunt {
public:
    [[nodiscard]] int quota() const noexcept override { return 3; }
    [[nodiscard]] std::chrono::days duree() const noexcept override {
        return std::chrono::days{14};
    }
};

class RegleEnseignant final : public RegleEmprunt {
public:
    [[nodiscard]] int quota() const noexcept override { return 8; }
    [[nodiscard]] std::chrono::days duree() const noexcept override {
        return std::chrono::days{30};
    }
};

enum class TypeUsager { Etudiant, Enseignant };

[[nodiscard]] inline std::unique_ptr<RegleEmprunt> creerRegle(TypeUsager type) {
    if (type == TypeUsager::Etudiant) {
        return std::make_unique<RegleEtudiant>();
    }
    return std::make_unique<RegleEnseignant>();
}

} // namespace uin::bibliotheque
