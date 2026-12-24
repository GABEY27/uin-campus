#pragma once
#include <string>
#include <string_view>

namespace uin {

class Matricule {
public:
    static constexpr std::string_view prefixe = "UIN";

    // Classe imbriquée : fabrique des matricules UIN-AAAA-NNN en séquence.
    class Generateur {
    public:
        explicit Generateur(int annee);
        [[nodiscard]] Matricule prochain();

    private:
        int annee_;
        int compteur_ = 0;
    };

    explicit Matricule(std::string valeur);

    [[nodiscard]] const std::string& valeur() const;
    [[nodiscard]] static bool estValide(std::string_view texte);

    bool operator==(const Matricule& autre) const = default;

private:
    std::string valeur_;
};

} // namespace uin