#pragma once
#include <compare>
#include <expected>
#include <format>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include "uincampus/regles.hpp"

namespace uin {

class Note {
public:
    constexpr explicit Note(double valeur) : valeur_(valeur) {
        if (!estNoteValide(valeur)) {
            throw std::invalid_argument("La note doit etre entre 0 et 20");
        }
    }

    // Erreur attendue, pas d'exception : la valeur ou la raison du refus.
    [[nodiscard]] static std::expected<Note, std::string> essayer(double valeur) {
        if (!estNoteValide(valeur)) {
            return std::unexpected{"note hors de [0, 20] : " +
                                   std::format("{}", valeur)};
        }
        return Note{valeur};
    }

    [[nodiscard]] static Note depuisBareme(double points, double bareme);
    [[nodiscard]] constexpr double valeur() const { return valeur_; }
    [[nodiscard]] constexpr bool estValidee() const { return valeur_ >= seuilValidation; }

    constexpr Note& operator+=(double delta) {
        *this = Note{valeur_ + delta};
        return *this;
    }
    constexpr Note& operator-=(double delta) {
        *this = Note{valeur_ - delta};
        return *this;
    }

    [[nodiscard]] friend constexpr Note operator+(Note note, double delta) {
        note += delta;
        return note;
    }
    [[nodiscard]] friend constexpr Note operator-(Note note, double delta) {
        note -= delta;
        return note;
    }
    [[nodiscard]] friend constexpr Note operator-(Note note) {
        return Note{noteMax - note.valeur_};
    }

    bool operator==(const Note& autre) const = default;
    auto operator<=>(const Note& autre) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Note& note) {
        return os << note.valeur_ << "/20";
    }
    friend std::istream& operator>>(std::istream& is, Note& note) {
        double valeur{};
        if (!(is >> valeur)) return is;
        try {
            note = Note{valeur};
        } catch (const std::invalid_argument&) {
            is.setstate(std::ios::failbit);
        }
        return is;
    }

private:
    double valeur_;
};

namespace litteraux {
consteval Note operator""_note(long double valeur) {
    return Note{static_cast<double>(valeur)};
}
consteval Note operator""_note(unsigned long long valeur) {
    return Note{static_cast<double>(valeur)};
}
} // namespace litteraux

} // namespace uin

template <>
struct std::formatter<uin::Note> {
    std::string spec;
    constexpr auto parse(std::format_parse_context& ctx) {
        auto it = ctx.begin();
        while (it != ctx.end() && *it != '}') {
            spec.push_back(*it);
            ++it;
        }
        return it;
    }
    auto format(const uin::Note& note, std::format_context& ctx) const {
        double valeur = note.valeur();
        std::string texte = spec.empty()
            ? std::format("{}", valeur)
            : std::vformat("{:" + spec + "}", std::make_format_args(valeur));
        texte += "/20";
        return std::format_to(ctx.out(), "{}", texte);
    }
};