# Rapport final — Module Bibliothèque

## Contexte et objectif

Le module Bibliothèque gère le catalogue d'ouvrages, les exemplaires, les emprunts et les retours des étudiants et des enseignants de l'UIN. Il s'appuie sur une version provisoire du socle UIN-Campus décrite dans `docs/socle_provisoire.md`. Le module étend ce socle sans modifier ses sources.

## Travail réalisé

- Socle provisoire : matricule, personne, étudiant, enseignant, campus, erreurs et version.
- Domaine existant du module : `Isbn`, `Cote`, `Ouvrage`, `Exemplaire`, `RegleEmprunt`, `Emprunt`, pénalités et erreurs métier.
- Service `Bibliotheque` : ajout d'ouvrages et d'exemplaires, emprunt, retour, calcul des jours de suspension, liste des retards.
- Recherche partielle et insensible à la casse par titre, auteur et cote.
- Persistance CSV des ouvrages, exemplaires et emprunts, avec sauvegarde sûre, export UTF-8 pour tableur et import tout-ou-rien avec rapport d'erreurs.
- Application console `uin-bibliotheque` avec options, menu de quatorze actions, validation des saisies et vérification des usagers contre le campus.
- Programme de vérification couvrant les tests incontournables et la recherche.
- Jeux de données d'exemple dans `poo_gang/modules/bibliotheque/donnees/`.
- Documentation : `README.md`, `docs/conception.md`, `docs/socle_provisoire.md`, `docs/rapport.md` et `JOURNAL.md`.

## Couverture des exigences

| Exigence | Réalisation |
|---|---|
| BIB-01 | `Ouvrage`, `Exemplaire`, `Isbn`, `Cote`, `Bibliotheque::ajouter_ouvrage` et `Bibliotheque::ajouter_exemplaire`. |
| BIB-02 | `Bibliotheque::emprunter` et `Bibliotheque::rendre`, avec des identifiants d'usagers du socle et vérification du campus dans l'application. |
| BIB-03 | `RegleEmprunt` : trois ouvrages et quatorze jours pour un étudiant, huit ouvrages et trente jours pour un enseignant. |
| BIB-04 | `Emprunt::en_retard`, `Emprunt::jours_de_retard`, `Bibliotheque::lister_retards` et `jours_de_suspension`. |
| BIB-05 | `rechercher_par_titre`, `rechercher_par_auteur` et `rechercher_par_cote`. |

## Modifications hors Partie 3

- `poo_gang/modules/bibliotheque/CMakeLists.txt` : ajout des trois sources de la Partie 2 à la bibliothèque et création des cibles `uin-bibliotheque` et `uincampus_bibliotheque_verification`.
- `poo_gang/modules/bibliotheque/src/persistance_csv.cpp` : les auteurs exportés passent par `champ_sur` afin que les séparateurs interdits soient contrôlés.
- Les autres sources des parties 1 et 2 n'ont pas été modifiées.

## Vérifications exécutées

### Construction

Depuis `poo_gang/` :

```
cmake --preset debug
cmake --build --preset debug
```

La configuration et la construction des dix-huit étapes ont réussi sans avertissement. Le preset `debug` active AddressSanitizer et UBSan.

### Programme de vérification

Commande exécutée depuis `poo_gang/build/debug/` :

```
./modules/bibliotheque/uincampus_bibliotheque_verification
```

Sortie obtenue :

```
OK : emprunt au-dela du quota refuse
OK : retour d'un exemplaire non emprunte refuse
OK : retour le jour de l'echeance et le lendemain
OK : aller-retour des trois fichiers CSV avec emprunt
OK : fichier invalide refuse
OK : recherche par titre, auteur et cote
```

Code de retour : `0`.

### Essais de l'application

- `--aide` affiche l'usage, les cinq options et leur description ; code `0`.
- `--version` affiche `uin-bibliotheque 1.0.0` ; code `0`.
- Le chargement des données d'exemple avec `--verbeux` affiche `Campus : 5 usagers, 4 ouvrages, 7 exemplaires, 3 emprunts`.
- Les actions de lecture ont été exécutées sur les données d'exemple : rapport catalogue, rapport des emprunts, recherches par titre, auteur et cote. Au 2026-12-25, la liste des retards contient l'emprunt de `UIN-2026-001` pour l'exemplaire 2, avec 21 jours de retard.
- Un cycle complet sur une copie temporaire a réussi : ajout d'un ouvrage, ajout d'un exemplaire, emprunt, retour le jour même, export tableur et sauvegarde CSV. L'ouvrage ajouté est présent dans l'export et dans le fichier `ouvrages.csv` sauvegardé.
- Sur une copie temporaire, un import valide a été accepté et un import contenant des doublons a été refusé avec la liste des erreurs par ligne.
- Fin de l'entrée standard : code `2` et message `Saisie interrompue : fin de l'entrée`.
- Option inconnue ou option obligatoire manquante : code `1` et message explicite.
- Fichier `ouvrages.csv` invalide : code `1` et erreur `ouvrages.csv, ligne 2 : ISBN-13 invalide : 9780131103628`.
- Emprunt référençant un usager absent du campus : code `1` et message `usager inconnu : UIN-2026-999`.

Les essais d'écriture ont été réalisés sur des copies temporaires et n'ont pas modifié les données d'exemple du dépôt.

## Limites

- Les fonctionnalités avancées du sujet (réservations, prolongations, historique et statistiques, lettres de relance, annulation) ne sont pas implémentées.
- Les jours de suspension sont calculés et affichés, mais aucun historique de suspension n'est conservé entre deux sessions.
- Le socle provisoire ne couvre ni les UE, ni les notes, ni les autres types d'usagers du socle complet.
- L'application ne propose pas de modification de la règle d'emprunt ; les valeurs sont fixées par `RegleEmprunt`.
- La lecture et l'écriture CSV ne gèrent pas les guillemets d'échappement ; les valeurs contenant un séparateur sont refusées à l'écriture.

## Déclaration d'usage d'un assistant IA

Un assistant IA de développement (`opencode`) a été utilisé pour rédiger le socle provisoire UIN-Campus, l'application console, le programme de vérification, les jeux de données, la configuration CMake et la documentation de la Partie 3, ainsi que pour proposer l'ajustement de l'export des auteurs et des cibles CMake de la Partie 2. L'équipe reste responsable de la relecture, de la compilation, de l'exécution des vérifications et du contenu final du dépôt.
