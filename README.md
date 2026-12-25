# UIN-Campus — Module Bibliothèque

Module de gestion de la bibliothèque universitaire de l'UIN, construit au-dessus du socle UIN-Campus.
Il gère les ouvrages et leurs exemplaires, les emprunts et les retours des étudiants et des enseignants, les retards avec calcul des jours de suspension, et la recherche dans le catalogue.
Les données sont sauvegardées et rechargées en CSV, avec un export lisible dans un tableur français.
Projet intégrateur de POO en C++ moderne (C++23), Université Islamique du Niger, année 2026-2027.

## Équipe

- Bassirou Amadou Abdoul Razak — responsable de conception (domaine)
- Amadou Albora Naba Mouhamadou Ali — responsable qualité (services et persistance)
- Mahaman Sani Habou Nabil — responsable de livraison (application, vérification, documentation)

## Prérequis

- CMake 3.25+, Ninja
- GCC 14+ ou Clang 18+
- Git

## Organisation du dépôt

Le code du projet se trouve dans `poo_gang/`. Le dossier contient le socle provisoire UIN-Campus, le module Bibliothèque, ses données d'exemple, l'application, le programme de vérification et la documentation.

```
sujet-1-poo/
├── README.md                         ce fichier
├── .gitignore
└── poo_gang/
    ├── CMakeLists.txt                configuration racine
    ├── CMakePresets.json             presets debug et release
    ├── include/uincampus/            en-têtes du socle provisoire
    ├── src/                          implémentation du socle provisoire
    ├── modules/bibliotheque/
    │   ├── CMakeLists.txt            cibles du module
    │   ├── include/uincampus/bibliotheque/   en-têtes publics du module
    │   ├── src/                      domaine, service, recherche et persistance
    │   ├── app/main.cpp              application console uin-bibliotheque
    │   ├── verification/verification.cpp programme de vérification
    │   └── donnees/                  jeux de données d'exemple
    ├── docs/
    │   ├── conception.md             dossier de conception
    │   ├── socle_provisoire.md       description du socle reconstitué
    │   └── rapport.md                rapport final
    └── JOURNAL.md                    journal de bord
```

## Construction et tests

Les commandes suivantes sont à exécuter depuis `poo_gang/` :

```
cmake --preset debug
cmake --build --preset debug
```

Le preset `debug` utilise Ninja et active AddressSanitizer et UBSan. Le preset `release` existe également.

Programme de vérification :

```
./build/debug/modules/bibliotheque/uincampus_bibliotheque_verification
```

Il exécute six cas dans un dossier temporaire (quota dépassé, retour d'un exemplaire non emprunté, échéance et lendemain, aller-retour des trois CSV avec emprunt en cours, fichier invalide refusé, recherches par titre, auteur et cote). Chaque cas affiche `OK` ou `ECHEC` et le programme renvoie `1` si un cas échoue.

## Utilisation

Depuis `poo_gang/` :

```
./build/debug/modules/bibliotheque/uin-bibliotheque \
    --campus modules/bibliotheque/donnees/campus.csv \
    --donnees modules/bibliotheque/donnees
```

Options :

| Option | Rôle |
|---|---|
| `--aide` | affiche l'aide |
| `--version` | affiche la version |
| `--campus FICHIER` | charge les usagers du socle (étudiants, enseignants) depuis un CSV |
| `--donnees DOSSIER` | charge le dossier contenant `ouvrages.csv`, `exemplaires.csv` et `emprunts.csv` |
| `--verbeux` | active le journal détaillé sur la sortie standard |

Les options `--campus` et `--donnees` sont obligatoires pour ouvrir le menu. Les options `--aide` et `--version` s'utilisent seules.

Le menu propose quatorze actions :

1. ajouter un ouvrage ;
2. ajouter un exemplaire ;
3. emprunter un exemplaire ;
4. rendre un exemplaire ;
5. rechercher par titre ;
6. rechercher par auteur ;
7. rechercher par cote ;
8. lister les retards à une date de référence ;
9. afficher le rapport du catalogue avec la disponibilité ;
10. afficher le rapport des emprunts en cours ;
11. exporter le catalogue pour un tableur ;
12. importer des ouvrages depuis un CSV ;
13. sauvegarder les données CSV ;
14. quitter.

Codes de retour : `0` succès, `1` erreur, `2` saisie interrompue (Ctrl+D).

## Règles de gestion

| Type d'usager | Ouvrages maximum | Durée d'emprunt |
|---|---|---|
| Étudiant | 3 | 14 jours |
| Enseignant | 8 | 30 jours |

- Un exemplaire rendu le jour de l'échéance n'est pas en retard ; rendu le lendemain, il entraîne 1 jour de suspension (1 jour de suspension par jour de retard).
- Un emprunt est refusé si le quota est atteint ou si l'exemplaire n'est pas disponible.
- Un retour est refusé si aucun emprunt en cours ne correspond à l'exemplaire.
- Les dates sont au format `AAAA-MM-JJ`.

## Socle provisoire UIN-Campus

Le socle complet n'étant pas fourni dans ce dépôt, une version minimale a été reconstituée pour la Partie 3 dans `poo_gang/include/uincampus/` et `poo_gang/src/`. Elle fournit `Matricule`, `Personne`, `Etudiant`, `Enseignant`, `Campus`, les erreurs `uin::ErreurUIN` et la version. Elle ne couvre pas les UE, les notes, les semestres ni les promotions. Le détail est dans `docs/socle_provisoire.md`.

Le socle est compilé dans `uincampus_core` (alias `uin::core`). Le module Bibliothèque en dépend et ne modifie pas les sources du socle.

## Jeux de données

Les fichiers d'exemple sont dans `poo_gang/modules/bibliotheque/donnees/` :

- `campus.csv` : usagers du campus (3 étudiants et 2 enseignants), en-tête `type;identifiant;nom;prenom;grade;specialite` ;
- `ouvrages.csv` : catalogue, en-tête `isbn;titre;auteurs;annee;cote` avec les auteurs séparés par `|` ;
- `exemplaires.csv` : 7 exemplaires, en-tête `numero;isbn` ;
- `emprunts.csv` : 3 emprunts en cours, en-tête `id_usager;numero_exemplaire;date_emprunt;duree_jours`, dont un emprunt en retard au 2026-12-25.

Les opérations d'écriture (sauvegarde, export, import) peuvent être essayées sur une copie du dossier `donnees/`. Le format d'import des ouvrages est `isbn;titre;auteurs;annee;cote` avec une ligne d'en-tête ; l'import est tout-ou-rien et signale les erreurs par numéro de ligne.

## Documentation et vérification

- `docs/conception.md` : architecture, diagramme de classes, invariants et choix de conception ;
- `docs/socle_provisoire.md` : périmètre et format du socle reconstitué ;
- `docs/rapport.md` : bilan, résultats des vérifications et limites ;
- `JOURNAL.md` : journal de bord établi à partir de l'historique Git.

## État du projet

- [x] Domaine : `Isbn`, `Cote`, `Ouvrage`, `Exemplaire`, `RegleEmprunt`, `Emprunt`, pénalités, exceptions métier
- [x] Service `Bibliotheque` : emprunter, rendre, retards
- [x] Recherche par titre, auteur, cote
- [x] Persistance CSV, export et import avec rapport d'erreurs
- [x] Application console : menu, options, rapports
- [x] Programme de vérification
- [x] Dossier de conception et rapport

## Déclaration d'usage d'un assistant IA

Un assistant IA de développement (`opencode`) a été utilisé pour rédiger le socle provisoire UIN-Campus, l'application console, le programme de vérification, les jeux de données, la configuration CMake et la documentation de la Partie 3, ainsi que pour proposer l'ajustement de l'export des auteurs et des cibles CMake de la Partie 2. L'équipe reste responsable de la relecture, de la compilation, de l'exécution des vérifications et du contenu final du dépôt.
