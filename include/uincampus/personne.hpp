#pragma once

#include <string>
#include <string_view>

namespace uin {

class Personne {
public:
    struct EtatCivil {
        std::string nom;
        std::string prenom;
    };

    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] const std::string& prenom() const;
    [[nodiscard]] std::string nomComplet() const;

protected:
    explicit Personne(EtatCivil etatCivil);
    ~Personne() = default;

    // Le destructeur declare ci-dessus bloque la generation
    // automatique du deplacement : on le redeclare a la main.
    Personne(const Personne&) = default;
    Personne& operator=(const Personne&) = default;
    Personne(Personne&&) noexcept = default;
    Personne& operator=(Personne&&) noexcept = default;

    static void verifierNonVide(std::string_view valeur, std::string_view champ);

private:
    EtatCivil etatCivil_;
};

} // namespace uin