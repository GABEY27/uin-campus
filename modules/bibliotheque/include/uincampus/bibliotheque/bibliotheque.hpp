#pragma once

#include <string>
#include <vector>

#include "uincampus/bibliotheque/catalogue.hpp"
#include "uincampus/bibliotheque/erreurs_bibliotheque.hpp"
#include "uincampus/bibliotheque/service_emprunts.hpp"

namespace uin::bibliotheque {

// Facade de fusion des deux parties : catalogue (BIB-01, BIB-05)
// et emprunts (BIB-02 a BIB-04), relies par le NumeroExemplaire.
// Regle de liaison : on ne peut emprunter qu'un exemplaire
// present au catalogue.
class Bibliotheque {
public:
    void ajouterOuvrage(Ouvrage ouvrage) { catalogue_.ajouterOuvrage(std::move(ouvrage)); }

    void ajouterExemplaire(NumeroExemplaire numero, const std::string& isbn) {
        catalogue_.ajouterExemplaire(std::move(numero), isbn);
    }

    [[nodiscard]] std::vector<Ouvrage> rechercher(const std::string& terme) const {
        return catalogue_.rechercher(terme);
    }

    const Emprunt& emprunter(const NumeroExemplaire& numero,
                             const std::string& matricule,
                             TypeUsager type, Date date) {
        if (!catalogue_.contientExemplaire(numero)) {
            throw ErreurBibliotheque{"exemplaire absent du catalogue : " + numero.valeur()};
        }
        return emprunts_.emprunter(numero, matricule, type, date);
    }

    void rendre(const NumeroExemplaire& numero, Date date) { emprunts_.rendre(numero, date); }

    void prolonger(const NumeroExemplaire& numero, TypeUsager type) {
        emprunts_.prolonger(numero, type);
    }

    [[nodiscard]] bool estDisponible(const NumeroExemplaire& numero) const {
        return catalogue_.contientExemplaire(numero) && !emprunts_.estEmprunte(numero);
    }

    [[nodiscard]] std::vector<NumeroExemplaire> exemplairesDisponibles(const std::string& isbn) const {
        std::vector<NumeroExemplaire> resultat;
        for (const NumeroExemplaire& numero : catalogue_.exemplairesDe(isbn)) {
            if (estDisponible(numero)) resultat.push_back(numero);
        }
        return resultat;
    }

    // Restauration au demarrage : emprunts relus depuis le fichier.
    void restaurerEmprunts(ServiceEmprunts emprunts) { emprunts_ = std::move(emprunts); }
    void restaurerCatalogue(Catalogue catalogue) { catalogue_ = std::move(catalogue); }

    [[nodiscard]] const Catalogue& catalogue() const noexcept { return catalogue_; }
    [[nodiscard]] const ServiceEmprunts& emprunts() const noexcept { return emprunts_; }

private:
    Catalogue catalogue_;
    ServiceEmprunts emprunts_;
};

} // namespace uin::bibliotheque
