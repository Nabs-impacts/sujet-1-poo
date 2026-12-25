# Socle provisoire UIN-Campus

## Objet

La Partie 3 du module Bibliothèque doit s'appuyer sur le socle UIN-Campus. En l'absence du dépôt complet du socle, une version minimale a été reconstituée dans `poo_gang/include/uincampus/` et `poo_gang/src/`. Elle fournit uniquement les types nécessaires au module Bibliothèque : identité des usagers, matricule, erreurs et version.

Cette reconstitution ne couvre pas les UE, les notes, les semestres ni les promotions. Elle est compilée dans la bibliothèque statique `uincampus_core` (alias `uin::core`) et exposée par le dossier d'en-têtes `poo_gang/include/`.

## Composants fournis

| Composant | Fichiers | Rôle et invariants |
|---|---|---|
| `uin::Matricule` | `matricule.hpp`, `matricule.cpp` | Identifiant étudiant au format `UIN-AAAA-NNN` avec `NNN` compris entre `001` et `999`. Le constructeur refuse un texte invalide. `Matricule::Generateur` produit des matricules successifs pour une année et s'arrête par `CapaciteAtteinte` après `999`. |
| `uin::EtatCivil`, `uin::Personne` | `personne.hpp`, `personne.cpp` | Nom et prénom obligatoires (non vides après suppression des espaces et tabulations). `nomComplet()` renvoie `prenom nom`. La classe est prévue pour l'héritage public. |
| `uin::Identite`, `uin::Etudiant` | `etudiant.hpp`, `etudiant.cpp` | Un étudiant possède un matricule et un état civil. Aucune UE ni note n'est modélisée. |
| `uin::Grade`, `uin::Enseignant` | `enseignant.hpp`, `enseignant.cpp` | Grade limité à `Assistant`, `MaitreAssistant`, `MaitreDeConferences`, `Professeur`. La spécialité est obligatoire. `nomComplet()` ajoute le titre `Dr` ou `Pr` selon le grade. |
| `uin::Campus`, `uin::UsagerCampus` | `campus.hpp`, `campus.cpp` | Un campus contient les étudiants, les enseignants et une vue commune `usagers`. Les fonctions `est_usager_connu`, `est_enseignant`, `nom_usager` et `charger_campus_csv` permettent au module d'identifier un emprunteur sans dépendre de sa classe concrète. |
| Erreurs du socle | `erreurs.hpp` | `ErreurUIN` dérive de `std::runtime_error`. Les erreurs spécialisées sont `ConflitDonnees`, `CapaciteAtteinte`, `SaisieInterrompue`, `FormatInvalide` et `ErreurFichier`. |
| Version | `version.hpp`, `version.cpp` | `uin::version()` renvoie la version du projet CMake, transmise par la macro de compilation `UIN_VERSION`. |

## Format du fichier campus

Le fichier passé à `--campus` est un CSV séparé par des points-virgules. Son en-tête est exactement :

```
type;identifiant;nom;prenom;grade;specialite
```

Règles de lecture :

- le BOM UTF-8 et les fins de ligne CRLF sont acceptés ;
- les lignes vides sont ignorées ;
- chaque ligne non vide comporte six champs ;
- `type` vaut `etudiant` ou `enseignant` ;
- un identifiant déjà présent dans le campus est refusé ;
- pour un étudiant, `identifiant` doit être un `Matricule` valide ; les champs `grade` et `specialite` sont ignorés et laissés vides dans les données d'exemple ;
- pour un enseignant, `grade` doit être l'un des quatre libellés exacts `Assistant`, `MaitreAssistant`, `MaitreDeConferences` ou `Professeur`, et `specialite` doit être non vide ;
- nom et prénom doivent être non vides ;
- une erreur indique le fichier et le numéro de ligne sous forme de `FormatInvalide` ; un fichier absent ou illisible produit `ErreurFichier`.

Le jeu de données `poo_gang/modules/bibliotheque/donnees/campus.csv` contient trois étudiants et deux enseignants respectant ce format.

## Choix et limites

- Le socle est réduit à ce que le module utilise réellement : pas de hiérarchie `Administratif`, pas de cours, pas de notes.
- Les liens entre le module Bibliothèque et les usagers du campus passent par l'identifiant sous forme de texte, conformément à la règle d'or du cahier des charges.
- Le chargeur ne vérifie pas le format des identifiants des enseignants et n'interdit pas explicitement un identifiant vide ; la duplication est en revanche refusée.
- Les en-têtes publics du socle sont dans `poo_gang/include/uincampus/`, tandis que les en-têtes du module restent dans `poo_gang/modules/bibliotheque/include/uincampus/bibliotheque/`.
- Le module ne modifie pas les sources du socle. Les ajustements réalisés dans les parties 1 et 2 sont limités aux sources du module et à leur configuration CMake.
