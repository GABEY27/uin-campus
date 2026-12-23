#pragma once

namespace uin {

class Note {
public:
    explicit Note(double valeur);

    // Constructeur nommé : convertit des points sur un barème en note sur 20.
    // Ex. depuisBareme(45, 60) -> 15/20. Lève si barème <= 0 ou points hors [0, barème].
    [[nodiscard]] static Note depuisBareme(double points, double bareme);

    [[nodiscard]] double valeur() const;
    [[nodiscard]] bool estValidee() const;

    bool operator==(const Note& autre) const = default;

private:
    double valeur_;
};

} // namespace uin