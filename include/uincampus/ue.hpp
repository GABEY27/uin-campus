#pragma once
#include "uincampus/mode_evaluation.hpp"
#include "uincampus/note.hpp"

#include <memory>
#include <span>
#include <string>

namespace uin {

class UE {
public:
    UE(std::string code, std::string intitule, int credits, double coefficient,
       std::unique_ptr<ModeEvaluation> mode);
    UE(std::string code, std::string intitule, int credits, double coefficient);
    UE(std::string code, std::string intitule, int credits);

    // Copie profonde : le mode est clone, pas partage.
    UE(const UE& autre);
    UE& operator=(const UE& autre);
    UE(UE&&) noexcept = default;
    UE& operator=(UE&&) noexcept = default;
    ~UE() = default;

    [[nodiscard]] const std::string& code() const;
    [[nodiscard]] const std::string& intitule() const;
    [[nodiscard]] int credits() const;
    [[nodiscard]] double coefficient() const;
    [[nodiscard]] const ModeEvaluation& mode() const;
    [[nodiscard]] Note calculerNote(std::span<const Note> epreuves) const;

    bool operator==(const UE& autre) const;

private:
    std::string code_;
    std::string intitule_;
    int credits_;
    double coefficient_;
    std::unique_ptr<ModeEvaluation> mode_;
};

} // namespace uin