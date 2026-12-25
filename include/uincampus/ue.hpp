#pragma once
#include "uincampus/mode_evaluation.hpp"
#include "uincampus/note.hpp"

#include <memory>
#include <span>
#include <string>

namespace uin {

// Objet valeur immuable. Son mode d'evaluation, lui aussi immuable,
// est partage entre les copies (shared_ptr<const ...>).
class UE {
public:
    // Si mode est nul, l'UE est evaluee par un examen seul.
    UE(std::string code, std::string intitule, int credits, double coefficient,
       std::shared_ptr<const ModeEvaluation> mode = nullptr);
    UE(std::string code, std::string intitule, int credits);

    [[nodiscard]] const std::string& code() const { return code_; }
    [[nodiscard]] const std::string& intitule() const { return intitule_; }
    [[nodiscard]] int credits() const { return credits_; }
    [[nodiscard]] double coefficient() const { return coefficient_; }
    [[nodiscard]] const ModeEvaluation& mode() const { return *mode_; }

    // Loi de Demeter : l'UE calcule elle-meme sa note finale.
    [[nodiscard]] Note calculerNote(std::span<const Note> epreuves) const {
        return mode_->calculerNote(epreuves);
    }

    bool operator==(const UE& autre) const { return code_ == autre.code_; }

private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
    std::shared_ptr<const ModeEvaluation> mode_;
};

} // namespace uin