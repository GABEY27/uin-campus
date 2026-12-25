#pragma once
#include "uincampus/note.hpp"

#include <cstddef>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace uin {

enum class TypeEvaluation {
    ExamenSeul,
    ControleContinuEtExamen,
    MoyenneDesDevoirs
};

// Description serialisable d'un mode : type + parametres.
struct ParametresEvaluation {
    TypeEvaluation type = TypeEvaluation::ExamenSeul;
    double poidsControleContinu = 0.4;
    int nombreDevoirs = 1;
};

// NVI : l'interface publique est non virtuelle, elle valide
// puis delegue au crochet virtuel prive calculer().
class ModeEvaluation {
public:
    virtual ~ModeEvaluation() = default;

    [[nodiscard]] Note calculerNote(std::span<const Note> epreuves) const;
    [[nodiscard]] virtual std::string_view libelle() const = 0;
    [[nodiscard]] virtual std::vector<std::string> nomsEpreuves() const = 0;
    [[nodiscard]] virtual std::unique_ptr<ModeEvaluation> cloner() const = 0;
    [[nodiscard]] virtual ParametresEvaluation parametres() const = 0;

protected:
    ModeEvaluation() = default;
    ModeEvaluation(const ModeEvaluation&) = default;
    ModeEvaluation& operator=(const ModeEvaluation&) = default;
    ModeEvaluation(ModeEvaluation&&) noexcept = default;
    ModeEvaluation& operator=(ModeEvaluation&&) noexcept = default;

    static void verifierNombre(std::span<const Note> epreuves, std::size_t attendu);

private:
    [[nodiscard]] virtual Note calculer(std::span<const Note> epreuves) const = 0;
};

// Fabrique : reconstruit un mode depuis ses parametres (chargement JSON).
[[nodiscard]] std::unique_ptr<ModeEvaluation> creerModeEvaluation(
    const ParametresEvaluation& parametres);

class ExamenSeul final : public ModeEvaluation {
public:
    [[nodiscard]] std::string_view libelle() const override { return "Examen seul"; }
    [[nodiscard]] std::vector<std::string> nomsEpreuves() const override {
        return {"Examen"};
    }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<ExamenSeul>(*this);
    }
    [[nodiscard]] ParametresEvaluation parametres() const override {
        return {.type = TypeEvaluation::ExamenSeul};
    }

private:
    [[nodiscard]] Note calculer(std::span<const Note> epreuves) const override;
};

class ControleContinuEtExamen final : public ModeEvaluation {
public:
    explicit ControleContinuEtExamen(double poidsControleContinu = 0.4);

    [[nodiscard]] std::string_view libelle() const override {
        return "Controle continu et examen";
    }
    [[nodiscard]] std::vector<std::string> nomsEpreuves() const override {
        return {"Controle continu", "Examen"};
    }
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<ControleContinuEtExamen>(*this);
    }
    [[nodiscard]] ParametresEvaluation parametres() const override {
        return {.type = TypeEvaluation::ControleContinuEtExamen,
                .poidsControleContinu = poidsControleContinu_};
    }
    [[nodiscard]] double poidsControleContinu() const { return poidsControleContinu_; }

private:
    [[nodiscard]] Note calculer(std::span<const Note> epreuves) const override;
    double poidsControleContinu_;
};

class MoyenneDesDevoirs final : public ModeEvaluation {
public:
    explicit MoyenneDesDevoirs(std::size_t nombreDevoirs);

    [[nodiscard]] std::string_view libelle() const override {
        return "Moyenne des devoirs";
    }
    [[nodiscard]] std::vector<std::string> nomsEpreuves() const override;
    [[nodiscard]] std::unique_ptr<ModeEvaluation> cloner() const override {
        return std::make_unique<MoyenneDesDevoirs>(*this);
    }
    [[nodiscard]] ParametresEvaluation parametres() const override {
        return {.type = TypeEvaluation::MoyenneDesDevoirs,
                .nombreDevoirs = static_cast<int>(nombreDevoirs_)};
    }
    [[nodiscard]] std::size_t nombreDevoirs() const { return nombreDevoirs_; }

private:
    [[nodiscard]] Note calculer(std::span<const Note> epreuves) const override;
    std::size_t nombreDevoirs_;
};

} // namespace uin