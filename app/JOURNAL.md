# Journal de bord

Ce journal résume le déroulement du projet à partir de l'historique Git. Les dates, les auteurs et les messages correspondent aux commits enregistrés dans le dépôt.

## Semaine du 7 décembre 2026

Travail réalisé :

| Date | Commit | Auteur | Message |
|---|---|---|---|
| 2026-12-07 | `8dc27f3` | Nabs-impacts | Premier commit |
| 2026-12-08 | `922ed39` | Mamba6389 | README mis à jour ! |
| 2026-12-09 | `1c7a574` | Mamba6389 | Update README.md |
| 2026-12-10 | `a827361` | Mamba6389 | Arborescence de base |
| 2026-12-10 | `a4426a0` | Mamba6389 | Update isbn.hpp |
| 2026-12-10 | `4148094` | Mamba6389 | Update isbn.hpp |
| 2026-12-10 | `6dde3a9` | Mamba6389 | mis à jour de erreurs.hpp |
| 2026-12-10 | `9bc6c0d` | Mamba6389 | Add CMake configuration for bibliotheque module |
| 2026-12-11 | `f2f73a7` | Ali.dev | ajout bibliotheque.hpp debut des ajouts des classes et definition des fonctions |
| 2026-12-13 | `eecb0b4` | Mamba6389 | Ajout de cote.hpp |
| 2026-12-13 | `179c84f` | Mamba6389 | Format code and fix indentation in cote.hpp |
| 2026-12-13 | `ac51003` | Mamba6389 | Ajout de emprunt.hpp |

Difficultés et décisions : cette première semaine a servi à poser le dépôt, l'arborescence et le squelette du module. Nous avons choisi de séparer les types métier (ISBN, cote, emprunt, etc.) dans des en-têtes distincts plutôt que de tout regrouper, pour limiter les dépendances et faciliter la compilation. Le CMake du module a été ajouté dès le 10 décembre pour que chacun puisse compiler au fil de l'eau. Plusieurs allers-retours ont été nécessaires sur `isbn.hpp`, `erreurs.hpp` et `cote.hpp` pour corriger les signatures et l'indentation.

## Semaine du 14 décembre 2026

Travail réalisé :

| Date | Commit | Auteur | Message |
|---|---|---|---|
| 2026-12-14 | `bb4ef80` | Mamba6389 | Ajout de exemplaire.hpp |
| 2026-12-14 | `528e382` | Mamba6389 | Add Ouvrage class for catalog titles |
| 2026-12-15 | `85c32b0` | Mamba6389 | Ajout de penalite.hpp |
| 2026-12-15 | `930d6db` | Mamba6389 | Ajout de regle_emprunt.hpp |
| 2026-12-16 | `51ba6e5` | Ali.dev | finalisation du file bibiotheque.hpp |
| 2026-12-16 | `423ff0e` | Ali.dev | implementation du fichier bibliotheque.cpp |
| 2026-12-17 | `61ff452` | Mamba6389 | Implement ISBN validation and normalization functions |
| 2026-12-17 | `7b79493` | Mamba6389 | Implement Exemplaire class for library management |
| 2026-12-17 | `ab3fef8` | Mamba6389 | Add Ouvrage class with input validation |
| 2026-12-17 | `4c99b01` | Ali.dev | modification de bibliotheque.hpp |
| 2026-12-17 | `db0ecea` | Ali.dev | Implement search functions in recherche.hpp |
| 2026-12-17 | `14c4724` | Ali.dev | ajout persistance_csv.hpp for CSV fichier operations |
| 2026-12-17 | `89e62f7` | Ali.dev | Refactor Bibliotheque methods and exception handling |
| 2026-12-17 | `f0276b9` | Ali.dev | Update project status in README.md |

Difficultés et décisions : les en-têtes du domaine ont été complétés, puis le service `Bibliotheque` et la recherche. La difficulté principale venait de l'interface entre `Bibliotheque` et les entités : nous avons décidé de faire porter les invariants par les constructeurs (`Isbn`, `Cote`, `Ouvrage`, `Exemplaire`) et de garder `Bibliotheque` comme point d'entrée pour les emprunts et les retours. Une passe de refactorisation a été faite le 17 décembre sur la gestion des exceptions et sur `bibliotheque.hpp` pour stabiliser les signatures avant d'attaquer la persistance.

## Semaine du 21 décembre 2026

Travail réalisé :

| Date | Commit | Auteur | Message |
|---|---|---|---|
| 2026-12-22 | `8f03e31` | Ali.dev | ajout de recherche .cpp |
| 2026-12-22 | `90ba88f` | Ali.dev | Implement CSV persistence for Bibliotheque module |
| 2026-12-25 | `3dd40c1` | Nabs-impacts | debut part 3 |
| 2026-12-25 | `133e1af` | Nabs-impacts | Renommer app en poo_gang |
| 2026-12-25 | `3195404` | Nabs-impacts | Ajouter erreurs.hpp du socle provisoire |
| 2026-12-25 | `84aa8e3` | Nabs-impacts | Ajouter matricule.hpp du socle provisoire |
| 2026-12-25 | `0258f05` | Nabs-impacts | Ajouter matricule.cpp du socle provisoire |
| 2026-12-25 | `cd64b55` | Nabs-impacts | Ajouter personne.hpp du socle provisoire |
| 2026-12-25 | `33e6fd6` | Nabs-impacts | Ajouter personne.cpp du socle provisoire |
| 2026-12-25 | `49daee2` | Nabs-impacts | Ajouter etudiant.hpp du socle provisoire |
| 2026-12-25 | `64198bd` | Nabs-impacts | Ajouter etudiant.cpp du socle provisoire |
| 2026-12-25 | `cc8c914` | Nabs-impacts | Ajouter enseignant.hpp du socle provisoire |
| 2026-12-25 | `7836f04` | Nabs-impacts | Ajouter enseignant.cpp du socle provisoire |
| 2026-12-25 | `d0e75de` | Nabs-impacts | Ajouter campus.hpp du socle provisoire |
| 2026-12-25 | `c0f7f5e` | Nabs-impacts | Ajouter campus.cpp du socle provisoire |
| 2026-12-25 | `fd05eb8` | Nabs-impacts | Ajouter version.hpp du socle provisoire |
| 2026-12-25 | `6b2cd0f` | Nabs-impacts | Ajouter version.cpp du socle provisoire |
| 2026-12-25 | `8ceb779` | Nabs-impacts | Configurer le CMake racine du socle provisoire |
| 2026-12-25 | `a00af38` | Nabs-impacts | Configurer les presets CMake avec debug Ninja |
| 2026-12-25 | `46e670d` | Nabs-impacts | Ajouter les sources partie 2 et les cibles partie 3 au CMake |
| 2026-12-25 | `2e9ab9e` | Nabs-impacts | Valider les auteurs exportes avec champ_sur |
| 2026-12-25 | `f2a1427` | Nabs-impacts | Ajouter le campus CSV d'exemple |
| 2026-12-25 | `e884d5b` | Nabs-impacts | Remplir le catalogue d'exemple |
| 2026-12-25 | `744ee78` | Nabs-impacts | Ajouter les exemplaires d'exemple |
| 2026-12-25 | `7b3ad5a` | Nabs-impacts | Remplir les emprunts d'exemple |
| 2026-12-25 | `b9df8f5` | Nabs-impacts | Ecrire l'application console uin-bibliotheque |
| 2026-12-25 | `584aa17` | Nabs-impacts | Ajouter le programme de verification |
| 2026-12-25 | `12b8257` | Nabs-impacts | Ignorer les fichiers de construction et le cours |
| 2026-12-25 | `9b72cb8` | Nabs-impacts | Documenter le socle provisoire |
| 2026-12-25 | `a634ef1` | Nabs-impacts | Rediger le dossier de conception |
| 2026-12-25 | `d6abccc` | Nabs-impacts | Rediger le rapport final |
| 2026-12-25 | `a6eb41c` | Nabs-impacts | Mettre a jour le README du projet |
| 2026-12-25 | `b961f7b` | Nabs-impacts | Rediger le journal de bord depuis l'historique Git |
| 2026-12-25 | `b248a15` | Nabs-impacts | fin partie 3 |

Difficultés et décisions : la recherche et la persistance CSV ont été implémentées le 22 décembre. Le 25 décembre, la Partie 3 a été ajoutée : socle provisoire, jeu de données, application console, programme de vérification et documentation. Le socle UIN-Campus complet n'étant pas disponible dans le dépôt, nous avons reconstitué une version réduite aux types utiles au module (matricule, personne, étudiant, enseignant, campus, erreurs). Le dossier a été renommé temporairement `poo_gang` puis remis sous `app/` avant le rendu. Les essais d'écriture ont été lancés sur une copie des données pour ne pas modifier les fichiers d'exemple.

## Répartition des contributions

- Mamba6389 : dépôt initial, arborescence, CMake du module, en-têtes du domaine (`isbn`, `cote`, `emprunt`, `exemplaire`, `ouvrage`, `penalite`, `regle_emprunt`) et implémentations correspondantes (`isbn.cpp`, `exemplaire.cpp`, `ouvrage.cpp`).
- Ali.dev : interface et implémentation de `Bibliotheque`, recherche (`recherche.hpp`, `recherche.cpp`) et persistance CSV (`persistance_csv.hpp`, `persistance_csv.cpp`).
- Nabs-impacts : Partie 3 (socle provisoire, données d'exemple, application `uin-bibliotheque`, programme de vérification) et documentation (`README.md`, dossier de conception, rapport, journal).

## Décisions notables

- Les liens entre le module et les usagers passent par l'identifiant sous forme de texte, sans dépendre de la classe concrète de l'usager.
- Les erreurs métier dérivent de `ErreurBibliotheque`, elle-même dérivée de `uin::ErreurUIN`.
- La sauvegarde passe par un fichier temporaire et l'import d'ouvrages est tout-ou-rien, avec un rapport d'erreurs par ligne.
- Les jours de suspension sont calculés et affichés lors du retour, mais aucun historique n'est conservé entre deux sessions.

## Revue croisée

Les relectures se sont faites au fil des commits : Mamba6389 et Ali.dev ont relu mutuellement les en-têtes et les implémentations du module avant l'ajout de la Partie 3, et Nabs-impacts a repris l'ensemble pour l'application, les vérifications et la documentation.
