#include "uincampus/administratif.hpp"

#include <utility>

namespace uin {

Administratif::Administratif(EtatCivil etatCivil, std::string service, std::string fonction)
    : Personne{std::move(etatCivil)},
      service_{std::move(service)},
      fonction_{std::move(fonction)} {
    verifierNonVide(service_, "service");
    verifierNonVide(fonction_, "fonction");
}

const std::string& Administratif::service() const { return service_; }
const std::string& Administratif::fonction() const { return fonction_; }

} // namespace uin