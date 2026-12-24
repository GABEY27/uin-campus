#pragma once
#include <array>
#include <format>
#include <ostream>
#include <string_view>

namespace uin {

inline constexpr double noteMin = 0.0;
inline constexpr double noteMax = 20.0;
inline constexpr double seuilValidation = 10.0;
inline constexpr std::array seuilsMentions{10.0, 12.0, 14.0, 16.0};

enum class Mention { Ajourne, Passable, AssezBien, Bien, TresBien };

constexpr bool estNoteValide(double note) {
    return note >= noteMin && note <= noteMax;
}

[[nodiscard]] Mention mentionPour(double moyenne);
[[nodiscard]] std::string_view libelle(Mention mention);

inline std::ostream& operator<<(std::ostream& os, Mention mention) {
    return os << libelle(mention);
}

constexpr Mention& operator++(Mention& mention) {
    if (mention != Mention::TresBien) {
        mention = static_cast<Mention>(static_cast<int>(mention) + 1);
    }
    return mention;
}
constexpr Mention operator++(Mention& mention, int) {
    Mention ancienne = mention;
    ++mention;
    return ancienne;
}
constexpr Mention& operator--(Mention& mention) {
    if (mention != Mention::Ajourne) {
        mention = static_cast<Mention>(static_cast<int>(mention) - 1);
    }
    return mention;
}
constexpr Mention operator--(Mention& mention, int) {
    Mention ancienne = mention;
    --mention;
    return ancienne;
}

} // namespace uin

template <>
struct std::formatter<uin::Mention> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }
    auto format(uin::Mention mention, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "{}", uin::libelle(mention));
    }
};