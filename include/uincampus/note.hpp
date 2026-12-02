#pragma once

namespace uin {

class Note {
public:
    explicit Note(double valeur);

    [[nodiscard]] double valeur() const;
    [[nodiscard]] bool estValidee() const;

    bool operator==(const Note& autre) const = default;

private:
    double valeur_;
};

} // namespace uin