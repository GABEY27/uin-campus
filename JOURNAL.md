# Journal du projet integrateur - Sujet 1, bibliotheque

## 2026-12-27
- Choix du sujet 1, bibliotheque universitaire, decoupage en deux
  parties : catalogue et emprunts.
- Branche feature/emprunts : regles d'emprunt et classe Emprunt
  (BIB-02, BIB-03, BIB-04), service des emprunts avec quota,
  suspension et prolongation.
- Persistance JSON versionnee des emprunts, sauvegarde atomique.
- Demonstration des emprunts et texte de presentation.

## 2026-12-28
- Presentation reportee au 31 decembre.
- Mise en conformite avec l'architecture imposee (section 6) :
  arborescence modules/bibliotheque, en-tetes sous
  include/uincampus/bibliotheque, espace de noms
  uin::bibliotheque, cible CMake uin-bibliotheque.
- Tests des emprunts rapatries dans le depot et branches a ctest.
- Dossier de conception et journal crees.

## 2026-12-29
- Menu interactif uin-bibliotheque : --campus, --donnees, --aide,
  --version, emprunter, rendre, prolonger, rapport des retards,
  export CSV et sauvegarde a la sortie.
- Annuaire des usagers branche sur le socle : etudiants par
  matricule, enseignant identifie ENS-001.
- ErreurBibliotheque derivee de uin::ErreurUIN.
- Objet valeur NumeroExemplaire : invariant, comparaisons,
  affichage et std::formatter.
- Dossier de conception reecrit a jour et fichier
  donnees/emprunts_exemple.json ajoute.
- Partie emprunts testee et poussee sur feature/emprunts.
  Reste la partie catalogue, puis la fusion des deux branches.

## 2026-12-29 (suite)
- Partie catalogue (BIB-01, BIB-05) : Ouvrage, Catalogue,
  exemplaires et recherche insensible a la casse, tests dedies.
- Classe Bibliotheque : fusion catalogue et emprunts par le
  NumeroExemplaire, emprunt refuse si exemplaire absent du
  catalogue, exemplaires disponibles. Tests de fusion.
- Fusion de feature/catalogue dans feature/emprunts.

## 2026-12-30
- Fusion du menu : main passe par la facade Bibliotheque,
  recherche et ajout d'ouvrage au menu (PR #2 mergee).
- Persistance du catalogue : format JSON version 2 (ouvrages,
  exemplaires, emprunts), lecture de la version 1 conservee,
  coherence emprunt/catalogue verifiee au chargement (PR #3
  mergee).
- Le test aller-retour a attrape un bug nlohmann : json{chaine}
  ecrivait date_retour_reel en tableau a un element.
- Dossier de conception mis a jour (format v2, tests, etat
  d'avancement).
- Test manuel de bout en bout du menu bibliotheque (scenario
  scripte) : emprunt etudiant 14 jours, rapport de retard
  (16 jours au 2026-10-01), prolongation +14 jours, retour,
  export CSV, sauvegarde et relecture des emprunts au
  redemarrage. Tout conforme.
- Fausse alerte "10. Quitter" : c'est l'affichage de la
  conversation qui renumerote les listes collees (0 devient
  10 apres 9). Verifie aux octets pres avec od -c, le menu
  affiche bien "0. Quitter".

## Demonstration complete
- scripts/demo.sh : enchaine gestion academique et bibliotheque.
- Verifie en build/ et build/debug (BUILD_DIR), code retour 0.
- Reste a faire : plus que la relecture croisee.

## Relecture croisee
- Build propre -Wall -Wextra, 3/3 tests, demo code retour 0.
- README : intro, modules et tests ajoutes (bibliotheque absente).
- Conception confrontee au code : format JSON v2, menu, --aide,
  --version, ENS-001, formatter : conformes.
- Reste a faire : aucun. Preparation de la soutenance.
