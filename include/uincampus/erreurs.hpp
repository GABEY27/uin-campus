#pragma once
#include <stdexcept>
#include <string>

namespace uin {

// Racine des erreurs metier d'UIN-Campus.
class ErreurUIN : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Donnee en double : code d'UE deja au programme, matricule deja inscrit.
class ConflitDonnees : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

// Capacite maximale atteinte : effectif de la promotion, generateur epuise.
class CapaciteAtteinte : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

// Fin d'entree pendant la saisie (Ctrl+D).
class SaisieInterrompue : public ErreurUIN {
public:
    SaisieInterrompue() : ErreurUIN{"Saisie interrompue"} {}
};

// Fichier de donnees illisible : syntaxe, champ absent, invariant viole.
class FormatInvalide : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

// Ecriture impossible : repertoire protege, disque plein...
class ErreurFichier : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

} // namespace uin