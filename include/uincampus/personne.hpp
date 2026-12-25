#pragma once

#include <string>
#include <string_view>

namespace uin {

// Classe de base abstraite et polymorphe.
class Personne {
public:
    struct EtatCivil {
        std::string nom;
        std::string prenom;
    };

    virtual ~Personne() = default;

    [[nodiscard]] const std::string& nom() const;
    [[nodiscard]] const std::string& prenom() const;

    // Virtuelle : les derivees peuvent ajouter un titre.
    [[nodiscard]] virtual std::string nomComplet() const;

    // Virtuelle pure : chaque derivee dit son statut.
    [[nodiscard]] virtual std::string_view statut() const = 0;

protected:
    explicit Personne(EtatCivil etatCivil);

    Personne(const Personne&) = default;
    Personne& operator=(const Personne&) = default;
    Personne(Personne&&) noexcept = default;
    Personne& operator=(Personne&&) noexcept = default;

    static void verifierNonVide(std::string_view valeur, std::string_view champ);

private:
    EtatCivil etatCivil_;
};

} // namespace uin