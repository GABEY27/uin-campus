#pragma once
#include <compare>
#include <cstddef>
#include <format>
#include <ostream>
#include <string>
#include <string_view>

namespace uin {

class Matricule {
public:
    static constexpr std::string_view prefixe = "UIN";

    class Generateur {
    public:
        explicit Generateur(int annee);
        // Reprise depuis un fichier de donnees.
        Generateur(int annee, int dernierNumero);
        [[nodiscard]] Matricule prochain();
        [[nodiscard]] int annee() const { return annee_; }
        [[nodiscard]] int dernierNumero() const { return compteur_; }

    private:
        int annee_;
        int compteur_ = 0;
    };

    explicit Matricule(std::string valeur);

    [[nodiscard]] const std::string& valeur() const;
    [[nodiscard]] static bool estValide(std::string_view texte);

    bool operator==(const Matricule& autre) const = default;
    auto operator<=>(const Matricule& autre) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Matricule& matricule) {
        return os << matricule.valeur_;
    }

private:
    std::string valeur_;
};

namespace litteraux {
inline Matricule operator""_matricule(const char* texte, std::size_t taille) {
    return Matricule{std::string{texte, taille}};
}
} // namespace litteraux

} // namespace uin

template <>
struct std::formatter<uin::Matricule> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
    auto format(const uin::Matricule& matricule, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "{}", matricule.valeur());
    }
};