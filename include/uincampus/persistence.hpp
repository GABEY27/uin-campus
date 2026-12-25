#pragma once
#include "uincampus/administratif.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/semestre.hpp"

#include <filesystem>
#include <iosfwd>

namespace uin {

// Tout l'etat de l'application, tel qu'il est sauvegarde.
struct EtatApplication {
    Promotion promotion;
    Semestre semestre;
    Enseignant responsable;
    Administratif agent;
    Matricule::Generateur generateur;
};

// Ecriture atomique : fichier temporaire puis renommage.
// Leve ErreurFichier si l'ecriture echoue.
void sauvegarder(const EtatApplication& etat,
                 const std::filesystem::path& chemin);

// Lecture validee : toute incoherence leve FormatInvalide,
// aucun etat partiel n'est produit.
[[nodiscard]] EtatApplication charger(const std::filesystem::path& chemin);

// Export CSV, separateur ';', champs quotes si necessaire.
void exporterCSV(std::ostream& flux, const Promotion& promotion);
void exporterCSV(const std::filesystem::path& chemin, const Promotion& promotion);

} // namespace uin