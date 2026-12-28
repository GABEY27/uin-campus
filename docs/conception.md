# Dossier de conception - Sujet 1, bibliotheque universitaire

## 1. Decoupage en equipe
Le module `modules/bibliotheque` est decoupe en deux parties :
- **Catalogue** : ouvrages, exemplaires, recherche (BIB-01, BIB-05).
- **Emprunts** : regles d'emprunt, quota, retard, prolongation,
  persistance (BIB-02, BIB-03, BIB-04). C'est la partie decrite ici.

Le socle UIN-Campus n'est pas modifie. Le seul branchement est
`add_subdirectory(modules/bibliotheque)` dans le CMake racine.
Espace de noms du module : `uin::bibliotheque`.

## 2. Regles metier realisees
- **BIB-02** : la duree depend du type d'usager. Etudiant : 14 jours.
  Enseignant : 30 jours.
- **BIB-03** : quota d'emprunts simultanes. Etudiant : 3.
  Enseignant : 8. Un exemplaire deja sorti ne peut pas etre
  emprunte une deuxieme fois.
- **BIB-04** : un retour en retard entraine une suspension d'autant
  de jours que le retard. Pendant la suspension, tout nouvel
  emprunt est refuse.
- **Prolongation** : ajoute une duree complete a la date de retour
  prevue, selon la regle de l'usager.

## 3. Classes
```text
RegleEmprunt (interface, patron Strategie)
    + quota() : int
    + duree() : days
    ^
    |-- RegleEtudiant    quota 3, duree 14 jours
    |-- RegleEnseignant  quota 8, duree 30 jours

Emprunt
    - numeroExemplaire, matricule
    - dateEmprunt, dateRetourPrevue, dateRetourReel (optionnel)
    + rendre(date), prolonger(regle)
    + joursDeRetard(date), estEnRetard(date)
    + restaurer(...) : reconstruction depuis la persistance

ServiceEmprunts
    - emprunts : liste des emprunts
    + emprunter(exemplaire, matricule, typeUsager, date)
    + rendre(exemplaire, date), prolonger(exemplaire, typeUsager)
    + estEmprunte(exemplaire), retards(date)
    + restaurer(emprunt) : reinjection depuis le fichier

Persistance (persistence_emprunts.hpp)
    + sauvegarderEmprunts(service, chemin)
    + chargerEmprunts(chemin) : ServiceEmprunts

## 4. Couches
- Domaine : RegleEmprunt, Emprunt, ServiceEmprunts.
  Aucune dependance a la console, aux fichiers ni a JSON.
- Services : persistence_emprunts.hpp, JSON versionne.
- Application : app/main.cpp, cible uin-bibliotheque,
  assemble et demontre le scenario.

## 5. Decisions techniques
- Dates en parametre : les methodes recoivent la date au lieu de
  lire l'horloge. Les tests simulent le 27 decembre puis le
  13 janvier sans attendre.
- std::chrono::year_month_day : connait le calendrier, refuse
  le 30 fevrier, traverse correctement les fins de mois et d'annee.
- Invariants verifies a la construction : numero d'exemplaire et
  matricule non vides, retour prevu apres l'emprunt. Un emprunt
  invalide n'existe jamais en memoire.
- Persistance JSON versionnee (version 1), sur le modele du socle :
  sauvegarde atomique par fichier temporaire puis renommage,
  chargement tout-ou-rien avec le nom du fichier et la cause en
  cas d'erreur.
- Patron Strategie pour les regles : ajouter un type d'usager ne
  modifie pas le code des emprunts.

## 6. Tests
modules/bibliotheque/tests/test_emprunts.cpp, cible
test_bibliotheque_emprunts, lance par :
ctest --test-dir build/modules/bibliotheque --output-on-failure
Couverture : BIB-02, BIB-03, BIB-04, prolongation, aller-retour
JSON, fichier corrompu refuse, date invalide refusee.

## 7. Reste a faire
- Partie catalogue, puis fusion des deux branches.
- Classe Bibliotheque commune, branchement catalogue/emprunts.
- Export CSV et menu console complet dans uin-bibliotheque.
