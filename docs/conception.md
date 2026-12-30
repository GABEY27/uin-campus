# Dossier de conception - Sujet 1, bibliotheque universitaire

## Equipe

- Universite : Universite Islamique au Niger
- Classe : Info 2
- Projet : Sujet 1 - Bibliotheque universitaire
- Membre 1 : GABEY Chaibou Abdoul Nasser, matricule Info-2504051, GitHub GABEY27
    - Partie : emprunts, BIB-02 a BIB-04, prolongation, persistance et menu
- Membre 2 : SEIDI Mohamed Abdourahmane Mohamed, matricule Info-2504080, GitHub m-7hamou227
    - Partie : catalogue, BIB-01 et BIB-05, ouvrages, exemplaires et recherche
- Fusion commune : classe Bibliotheque, menu commun et persistance JSON version 2

## 1. Perimetre
Module `modules/bibliotheque`, espace de noms `uin::bibliotheque`,
socle UIN-Campus non modifie. Socle fonctionnel vise en entier :
BIB-01 a BIB-05. Fonctionnalite avancee realisee : la prolongation.
Travail decoupe en deux parties, une par membre, sur deux branches
Git fusionnees ensuite :
- **Catalogue** (BIB-01, BIB-05) : ouvrages, exemplaires, recherche.
- **Emprunts** (BIB-02, BIB-03, BIB-04) : regles, quota, retard,
  prolongation, persistance, menu.
Les deux parties sont fusionnees : la classe Bibliotheque relie
catalogue et emprunts, le menu passe par elle, et la persistance
sauvegarde l'ensemble.

## 2. Cas d'utilisation
Acteur : le bibliothecaire, au comptoir.
1. Il charge les usagers du campus (`--campus donnees.json`) et la
   bibliotheque (`--donnees bibliotheque.json` : catalogue,
   exemplaires, emprunts) au lancement. Au premier lancement, un
   catalogue d'exemple est propose.
2. Un etudiant presente sa carte : matricule et numero
   d'exemplaire tapes. Refus si usager inconnu, exemplaire deja
   sorti, quota atteint ou usager suspendu pour retard.
3. Au retour : numero d'exemplaire et date. Un retour en retard
   suspend l'usager d'autant de jours que le retard.
4. Prolongation, liste des emprunts en cours, rapport des retards,
   export CSV.
5. Recherche d'ouvrage par titre ou auteur, exemplaires
   disponibles, ajout d'un ouvrage et d'un exemplaire.
6. En quittant, sauvegarde automatique du catalogue et des
   emprunts.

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

    Ouvrage (entite du catalogue)
        isbn, titre, auteur, annee
        invariants : isbn non vide, annee plausible
        doublon d'isbn refuse, numero d'exemplaire unique,
        exemplaire d'un isbn inconnu refuse

    Catalogue (service du domaine)
        ouvrages et exemplaires (numero + isbn)
        recherche par titre ou auteur, insensible a la casse
        contientExemplaire(numero)

    Bibliotheque (facade de fusion)
        possede un Catalogue et un ServiceEmprunts
        emprunter refuse un exemplaire absent du catalogue
        exemplairesDisponibles(isbn) : catalogue moins emprunts
        en cours
        rechercher(texte), ajouterOuvrage, ajouterExemplaire

    ErreurBibliotheque derive de uin::ErreurUIN (ET-18)
    Persistance : sauvegarderBibliotheque, chargerBibliotheque
        (sauvegarderEmprunts / chargerEmprunts conserves)

## 5. Relations et propriete
- Composition : ServiceEmprunts possede ses Emprunt par valeur
  dans un vector. Aucun pointeur proprietaire, aucun new manuel.
- Association par identifiant : un Emprunt connait le
  NumeroExemplaire et le matricule, pas les objets. C'est par ce
  numero que Bibliotheque relie catalogue et emprunts, sans
  coupler les deux services entre eux.
- Composition : Bibliotheque possede son Catalogue et son
  ServiceEmprunts par valeur.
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
  executable uin-bibliotheque, trois tests CTest : emprunts,
  catalogue, fusion.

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

## 8. Format du fichier de donnees
Version 2, ecrite par sauvegarderBibliotheque :
    {
      "version": 2,
      "ouvrages": [
        {"isbn": "978-0131103627", "titre": "Le langage C",
         "auteur": "Kernighan et Ritchie", "annee": 1988}
      ],
      "exemplaires": [
        {"numero": "EX-001", "isbn": "978-0131103627"}
      ],
      "emprunts": [
        {"exemplaire": "EX-001", "matricule": "UIN-2026-001",
         "date_emprunt": "2026-12-27",
         "date_retour_prevue": "2027-01-10",
         "date_retour_reel": null}
      ]
    }
La version 1 (emprunts seuls, sans catalogue) reste lisible :
chargerBibliotheque la charge avec un catalogue vide, et le
programme repart alors du catalogue d'exemple en conservant les
emprunts. Toute autre version est refusee. Coherence verifiee au
chargement : un emprunt visant un exemplaire absent du catalogue
est refuse quand le fichier contient un catalogue.

## 9. Tests
Trois cibles enregistrees dans CTest :
ctest --test-dir build --output-on-failure
- test_bibliotheque_emprunts : BIB-02 durees, BIB-03 quota et
  double emprunt, BIB-04 retard et suspension, cas limite de la
  penalite (jour meme et lendemain), annuaire du socle,
  prolongation, aller-retour JSON, fichier corrompu et date
  invalide refuses.
- test_bibliotheque_catalogue : BIB-01 ajouts, doublons et
  invariants, lien exemplaire vers ouvrage,
  BIB-05 recherche insensible a la casse.
- test_bibliotheque_fusion : emprunt refuse si exemplaire absent
  du catalogue, exemplaires disponibles, aller-retour persistance
  complet (catalogue, exemplaires, emprunts) et lecture de
  l'ancien format version 1.

## 10. Planning et roles
- GABEY Chaibou Abdoul Nasser (GitHub GABEY27), emprunts : BIB-02 a BIB-04, prolongation,
  persistance, menu, tests, branche feature/emprunts.
- SEIDI Mohamed Abdourahmane Mohamed (GitHub m-7hamou227), catalogue : BIB-01 et BIB-05, sa propre branche.
- Fusion : classe Bibliotheque reliant catalogue et emprunts par
  le NumeroExemplaire, menu branche dessus (PR #2), persistance
  du catalogue en format version 2 (PR #3).

## 11. Reste a faire
- Aucun : relecture croisee faite le 2026-12-30 (README complete, menu, format JSON et options verifies face au code).
