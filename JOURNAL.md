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
