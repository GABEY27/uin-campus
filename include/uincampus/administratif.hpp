#pragma once
#include "uincampus/personne.hpp"

#include <string>

namespace uin {

// final : personne ne peut heriter d'Administratif.
class Administratif final : public Personne {
public:
    Administratif(EtatCivil etatCivil, std::string service, std::string fonction);

    [[nodiscard]] const std::string& service() const;
    [[nodiscard]] const std::string& fonction() const;

private:
    std::string service_;
    std::string fonction_;
};

} // namespace uin