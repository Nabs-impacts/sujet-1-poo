# UIN-Campus — Module Bibliothèque

Module de gestion de la bibliothèque universitaire de l'UIN, construit au-dessus du socle UIN-Campus (le socle n'est pas modifié).
Il gère les ouvrages et leurs exemplaires, les emprunts et les retours des étudiants et des enseignants, les retards avec calcul des pénalités, et la recherche dans le catalogue.
Les données sont sauvegardées et rechargées en CSV, avec un export lisible dans un tableur français.
Projet intégrateur de POO en C++ moderne (C++20), Université Islamique du Niger, année 2026-2027.

## Équipe

- Bassirou Amadou Abdoul Razak — responsable de conception (domaine)
- Amadou Albora Naba Mouhamadou Ali — responsable qualité (services et persistance)
- Mahaman Sani Habou Nabil — responsable de livraison (application, vérification, documentation)

## Prérequis

- CMake 3.28+, Ninja
- GCC 14+ ou Clang 18+
- Git

## Construction et tests

```
cmake --preset debug
cmake --build --preset debug
```

Programme de vérification (au moins 5 cas : cas nominaux, erreurs, aller-retour par fichier) :

```
./build/debug/modules/bibliotheque/uincampus_bibliotheque_verification
```

Le programme affiche le résultat de chaque cas.

## Utilisation

```
./build/debug/modules/bibliotheque/uin-bibliotheque \
    --campus modules/bibliotheque/donnees/campus.json \
    --donnees modules/bibliotheque/donnees/ouvrages.csv
```

Options :

| Option | Rôle |
|---|---|
| `--aide` | affiche l'aide |
| `--version` | affiche la version |
| `--campus FICHIER` | charge les données du socle (étudiants, enseignants) |
| `--donnees FICHIER` | fichier de données du module |
| `--verbeux` | active le journal détaillé |

Codes de retour : `0` succès, `1` erreur, `2` saisie interrompue (Ctrl+D).

## Règles de gestion

| Type d'usager | Ouvrages maximum | Durée d'emprunt |
|---|---|---|
| Étudiant | 3 | 14 jours |
| Enseignant | 8 | 30 jours |

- Un exemplaire rendu le jour de l'échéance n'est pas en retard ; rendu le lendemain, il entraîne 1 jour de suspension (1 jour de suspension par jour de retard).
- Un emprunt est refusé si le quota est atteint ou si l'exemplaire n'est pas disponible.

## Jeux de données

Les fichiers d'exemple sont dans `modules/bibliotheque/donnees/` :

- `campus.json` : données du socle (étudiants, enseignants)
- `ouvrages.csv` : catalogue (ISBN, titre, auteurs, année, cote) et exemplaires
- `emprunts.csv` : emprunts en cours (usager, exemplaire, date d'emprunt)

Les dates sont au format `AAAA-MM-JJ`.

## Organisation du code

```
modules/bibliotheque/
├── include/uincampus/bibliotheque/   en-têtes publics (namespace uin::bibliotheque)
├── src/                              implémentation
├── app/main.cpp                      application console uin-bibliotheque
├── verification/                     programme de vérification
└── donnees/                          jeux de données d'exemple
```

Chaque classe est documentée par un commentaire qui énonce son rôle et son invariant.

## État du projet

- [x] Domaine : `Isbn`, `Cote`, `Ouvrage`, `Exemplaire`, `RegleEmprunt`, `Emprunt`, pénalités, exceptions métier
- [ ] Service `Bibliotheque` : emprunter, rendre, retards
- [ ] Recherche par titre, auteur, cote
- [ ] Persistance CSV, export et import avec rapport d'erreurs
- [ ] Application console : menu, options, rapports
- [ ] Programme de vérification
- [ ] Dossier de conception et rapport

