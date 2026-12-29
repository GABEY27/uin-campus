# Dossier de conception - Sujet 1, bibliotheque universitaire

## 1. Perimetre
Module `modules/bibliotheque`, espace de noms `uin::bibliotheque`,
socle UIN-Campus non modifie. Socle fonctionnel vise en entier :
BIB-01 a BIB-05. Fonctionnalite avancee realisee : la prolongation.
Travail decoupe en deux parties, une par membre, sur deux branches
Git fusionnees ensuite :
- **Catalogue** (BIB-01, BIB-05) : ouvrages, exemplaires, recherche.
- **Emprunts** (BIB-02, BIB-03, BIB-04) : regles, quota, retard,
  prolongation, persistance, menu. Partie decrite en detail ici.

## 2. Cas d'utilisation
Acteur : le bibliothecaire, au comptoir.
1. Il charge les usagers du campus (`--campus donnees.json`) et les
   emprunts (`--donnees emprunts.json`) au lancement.
2. Un etudiant presente sa carte : matricule et numero
   d'exemplaire tapes. Refus si usager inconnu, exemplaire deja
   sorti, quota atteint ou usager suspendu pour retard.
3. Au retour : numero d'exemplaire et date. Un retour en retard
   suspend l'usager d'autant de jours que le retard.
4. Prolongation, liste des emprunts en cours, rapport des retards,
   export CSV.
5. En quittant, sauvegarde automatique des emprunts.

## 3. Regles metier
- **BIB-02** : duree selon le type, etudiant 14 jours,
  enseignant 30 jours.
- **BIB-03** : quota simultane, etudiant 3, enseignant 8. Un
  exemplaire deja sorti ne peut pas etre emprunte deux fois.
- **BIB-04** : 1 jour de retard = 1 jour de suspension, a partir du
  lendemain du retour. Rendu le jour de l'echeance : rien. Rendu le
  lendemain : bloque le jour suivant.
- **Prolongation** : ajoute une duree complete selon la regle.

## 4. Classes et invariants
    NumeroExemplaire (objet valeur, ET-13)
        valeur jamais vide, sans espace ni ';'
        comparaisons == et <=>, operator<<, std::formatter

    RegleEmprunt (base abstraite, patron Strategie, ET-14)
        quota(), duree()
        |-- RegleEtudiant    quota 3, 14 jours
        |-- RegleEnseignant  quota 8, 30 jours

    Emprunt (entite)
        numeroExemplaire, matricule, dateEmprunt,
        dateRetourPrevue, dateRetourReel optionnel
        invariants : retour prevu apres l'emprunt, dates valides,
        un emprunt rendu ne se rend ni ne se prolonge plus
        rendre(date), prolonger(regle), joursDeRetard(date)

    ServiceEmprunts (service du domaine)
        vector<Emprunt>, proprietaire unique des emprunts
        emprunter, rendre, prolonger, estSuspendu, estEmprunte
        une operation refusee ne modifie rien (garantie forte)

    AnnuaireUsagers (lien avec le socle, EF-C01)
        construit depuis uin::EtatApplication (uin::charger)
        etudiants identifies par leur uin::Matricule
        l'enseignant du socle n'a pas de matricule :
        identifiant ENS-001 attribue par l'annuaire

    ErreurBibliotheque derive de uin::ErreurUIN (ET-18)
    Persistance : sauvegarderEmprunts, chargerEmprunts

## 5. Relations et propriete
- Composition : ServiceEmprunts possede ses Emprunt par valeur
  dans un vector. Aucun pointeur proprietaire, aucun new manuel.
- Association par identifiant : un Emprunt connait le
  NumeroExemplaire et le matricule, pas les objets. Le lien avec
  le catalogue se fera par ce numero lors de la fusion.
- Heritage : RegleEtudiant et RegleEnseignant derivent de
  RegleEmprunt ; ErreurBibliotheque derive de uin::ErreurUIN.
- Dependance : ServiceEmprunts utilise la regle du type d'usager,
  obtenue par reglePour, sans connaitre les classes concretes.

## 6. Couches
- Domaine : NumeroExemplaire, RegleEmprunt, Emprunt,
  ServiceEmprunts. Aucune dependance console, fichier ou JSON.
- Services : persistance JSON versionnee, annuaire des usagers.
- Application : app/main.cpp, cible uin-bibliotheque, menu console,
  arguments --campus, --donnees, --aide, --version.
- Bibliotheque CMake uincampus_bibliotheque liee a uincampus_core,
  executable uin-bibliotheque, test test_bibliotheque_emprunts.

## 7. Decisions techniques
- Dates en parametre, jamais l'horloge : les tests simulent le
  27 decembre puis le 13 janvier sans attendre.
- std::chrono::year_month_day : refuse le 30 fevrier, traverse
  les fins de mois et d'annee.
- Invariants a la construction : un emprunt invalide n'existe
  jamais en memoire, y compris relu depuis le fichier.
- Persistance sur le modele du socle : sauvegarde atomique par
  fichier temporaire puis renommage, chargement tout-ou-rien
  avec nom du fichier et cause en cas d'erreur.
- Strategie pour les regles : un nouveau type d'usager
  s'ajoute sans modifier le code des emprunts.

## 8. Format du fichier des emprunts
    {
      "version": 1,
      "emprunts": [
        {"exemplaire": "EX-001", "matricule": "UIN-2026-001",
         "date_emprunt": "2026-12-27",
         "date_retour_prevue": "2027-01-10",
         "date_retour_reel": null}
      ]
    }

## 9. Tests
modules/bibliotheque/tests/test_emprunts.cpp, cible
test_bibliotheque_emprunts, enregistree dans CTest :
ctest --test-dir build/modules/bibliotheque --output-on-failure
Couverture : BIB-02 durees, BIB-03 quota et double emprunt,
BIB-04 retard et suspension, cas limite de la penalite (jour
meme et lendemain), annuaire du socle, prolongation,
aller-retour JSON, fichier corrompu et date invalide refuses.

## 10. Planning et roles
- Membre 1, emprunts : BIB-02 a BIB-04, prolongation,
  persistance, menu, tests, branche feature/emprunts.
- Membre 2, catalogue : BIB-01 et BIB-05, sa propre branche.
- Fusion : branche commune, classe Bibliotheque reliant
  catalogue et emprunts par le NumeroExemplaire, demonstration
  complete, relecture croisee avant la soutenance.

## 11. Reste a faire
- Partie catalogue, puis fusion des deux branches.
- Classe Bibliotheque commune et branchement des deux parties.
- Demonstration complete sur le programme fusionne.
