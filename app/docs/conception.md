# Dossier de conception — Module Bibliothèque

## Périmètre

Le module répond aux exigences du socle fonctionnel BIB-01 à BIB-05 du sujet 1 :

- gérer les ouvrages et leurs exemplaires ;
- emprunter et rendre un exemplaire pour un étudiant ou un enseignant du campus ;
- appliquer les règles de quota et de durée par type d'usager ;
- calculer les retards et les jours de suspension ;
- rechercher les ouvrages par titre, auteur ou cote.

Les fonctionnalités avancées (réservations, prolongations, historique, statistiques, génération de lettres, annulation) ne sont pas implémentées.

## Architecture

Le projet est organisé autour de deux bibliothèques et de deux exécutables :

- `uincampus_core` (alias `uin::core`) : socle provisoire décrit dans `docs/socle_provisoire.md` ;
- `uincampus_bibliotheque` : domaine, services, recherche et persistance du module ;
- `uin-bibliotheque` : application console ;
- `uincampus_bibliotheque_verification` : programme de vérification.

Les dépendances vont du module vers le socle. `uincampus_bibliotheque` lie publiquement `uincampus_core` et n'utilise que les identifiants et fonctions publiques du socle. Les sources du socle ne dépendent jamais du module.

## Diagramme de classes

```mermaid
classDiagram
    class Isbn {
        +Isbn(texte)
        +valeur() string
    }
    class Cote {
        +Cote(valeur)
        +valeur() string
    }
    class Ouvrage {
        +Ouvrage(isbn, titre, auteurs, annee, cote)
        +isbn() Isbn
        +titre() string
        +auteurs() vector~string~
        +annee() int
        +cote() Cote
    }
    class EtatExemplaire {
        <<enumeration>>
        Disponible
        Emprunte
        Perdu
        EnReparation
    }
    class Exemplaire {
        +Exemplaire(numero, isbn)
        +numero() int
        +isbn() Isbn
        +etat() EtatExemplaire
        +disponible() bool
        +emprunter()
        +rendre()
        +declarer_perdu()
    }
    class TypeUsager {
        <<enumeration>>
        Etudiant
        Enseignant
    }
    class RegleEmprunt {
        +RegleEmprunt(max_ouvrages, duree)
        +max_ouvrages() size_t
        +duree() days
        +etudiant() RegleEmprunt
        +enseignant() RegleEmprunt
        +pour(type) RegleEmprunt
    }
    class Emprunt {
        +Jour
        +Emprunt(numero, id_usager, date_emprunt, duree)
        +numero_inventaire() int
        +id_usager() string
        +date_emprunt() Jour
        +echeance() Jour
        +en_retard(jour) bool
        +jours_de_retard(jour) days
    }
    class Bibliotheque {
        -ouvrages vector~Ouvrage~
        -exemplaires vector~Exemplaire~
        -emprunts vector~Emprunt~
        +ajouter_ouvrage(ouvrage)
        +ajouter_exemplaire(exemplaire)
        +emprunter(id_usager, type, numero, jour)
        +ajouter_emprunt(emprunt)
        +rendre(numero, jour) int
        +lister_retards(jour) vector~Emprunt~
        +contient_ouvrage(isbn) bool
        +ouvrages() vector~Ouvrage~
        +exemplaires() vector~Exemplaire~
        +emprunts() vector~Emprunt~
    }
    class RapportImport {
        +nb_importes int
        +erreurs vector~string~
        +reussi() bool
    }
    class ErreurBibliotheque {
        <<exception>>
    }
    class DonneeInvalide
    class QuotaDepasse
    class ExemplaireIndisponible
    class ElementInconnu

    Ouvrage "1" *-- "1" Isbn
    Ouvrage "1" *-- "1" Cote
    Exemplaire "1" *-- "1" Isbn
    Exemplaire "1" --> "1" EtatExemplaire
    Bibliotheque "1" *-- "0..*" Ouvrage
    Bibliotheque "1" *-- "0..*" Exemplaire
    Bibliotheque "1" *-- "0..*" Emprunt
    Emprunt "0..*" --> "1" RegleEmprunt : utilise la duree
    RegleEmprunt "1" --> "1" TypeUsager
    ErreurBibliotheque <|-- DonneeInvalide
    ErreurBibliotheque <|-- QuotaDepasse
    ErreurBibliotheque <|-- ExemplaireIndisponible
    ErreurBibliotheque <|-- ElementInconnu
```

## Responsabilités et invariants

### Objets valeur

- `Isbn` : conserve un ISBN-13 normalisé (tirets et espaces supprimés). L'invariant vérifie la longueur, les chiffres et la clé de contrôle modulo 10. Un `Isbn` construit est toujours valide.
- `Cote` : texte non vide, comparable. La cote sert aussi à la recherche partielle.
- `RegleEmprunt` : au moins un ouvrage autorisé et une durée d'au moins un jour. Les règles par défaut sont `3` ouvrages et `14` jours pour un étudiant, `8` ouvrages et `30` jours pour un enseignant.

### Entités

- `Ouvrage` : identifié par son ISBN, titre non vide, liste d'auteurs non vide, année comprise entre 1450 et 2100.
- `Exemplaire` : numéro d'inventaire strictement positif et ISBN d'un ouvrage du catalogue. Son état suit les transitions autorisées `Disponible -> Emprunte -> Disponible`; `declarer_perdu()` mène à `Perdu`. Toute transition incorrecte lève `ExemplaireIndisponible`.
- `Emprunt` : numéro d'inventaire positif, identifiant d'usager non vide, durée d'au moins un jour. L'échéance est la date d'emprunt augmentée de la durée. Un emprunt est en retard seulement si le jour de référence est strictement postérieur à l'échéance.

### Service `Bibliotheque`

`Bibliotheque` centralise les collections et maintient les invariants suivants :

- les ISBN des ouvrages sont uniques ;
- les numéros d'inventaire des exemplaires sont uniques ;
- un exemplaire référence un ouvrage présent dans le catalogue ;
- un exemplaire emprunté apparaît dans exactement un emprunt en cours ;
- un emprunt en cours référence un exemplaire existant et indisponible.

Operations principales :

- `ajouter_ouvrage` refuse un ISBN déjà présent par `DonneeInvalide` ;
- `ajouter_exemplaire` refuse un ISBN inconnu, un numéro déjà utilisé ou un exemplaire qui n'est pas disponible ;
- `emprunter` compte les emprunts en cours de l'usager, applique le quota de `RegleEmprunt::pour(type)`, puis ajoute l'emprunt et marque l'exemplaire emprunté ;
- `rendre` retrouve l'emprunt par le numéro d'inventaire, calcule les jours de retard, rend l'exemplaire disponible et retire l'emprunt ;
- `lister_retards` renvoie les emprunts dont l'échéance est dépassée au jour fourni.

Les erreurs métier dérivent de `ErreurBibliotheque`, elle-même dérivée de `uin::ErreurUIN` : `DonneeInvalide`, `QuotaDepasse`, `ExemplaireIndisponible` et `ElementInconnu`.

### Recherche

Les fonctions `rechercher_par_titre`, `rechercher_par_auteur` et `rechercher_par_cote` effectuent une recherche partielle insensible à la casse ASCII. La recherche par auteur réussit si au moins un auteur contient le motif. Les résultats sont des copies des ouvrages, sans modification de la bibliothèque.

### Persistance

Le dossier de données contient trois fichiers CSV séparés par `;` :

- `ouvrages.csv` : `isbn;titre;auteurs;annee;cote`, les auteurs étant séparés par `|` ;
- `exemplaires.csv` : `numero;isbn` ;
- `emprunts.csv` : `id_usager;numero_exemplaire;date_emprunt;duree_jours`.

`charger_csv` reconstruit la bibliothèque dans l'ordre ouvrages, exemplaires, emprunts et signale le fichier et la ligne en cas d'erreur. `sauvegarder_csv` écrit chaque fichier via un fichier temporaire puis le renomme, après avoir vérifié que les valeurs ne contiennent pas les séparateurs interdits. `exporter_ouvrages_tableur` produit un CSV UTF-8 avec BOM pour tableur ; les titres, auteurs et cotes passent par `champ_sur` et les auteurs sont réunis par `, `. `importer_ouvrages` fonctionne en tout-ou-rien sur une copie de la bibliothèque et renvoie un `RapportImport` contenant les erreurs par ligne.

## Application console

`uin-bibliotheque` accepte les options `--campus`, `--donnees`, `--verbeux`, `--aide` et `--version`. Les options `--campus` et `--donnees` sont obligatoires pour ouvrir le menu. L'application charge le campus et les données, vérifie que tous les emprunts référencent un usager connu du campus, puis propose les actions suivantes : ajout d'ouvrage, ajout d'exemplaire, emprunt, retour, trois recherches, liste des retards, rapport du catalogue avec disponibilité, rapport des emprunts, export tableur, import CSV, sauvegarde et quitter.

Les saisies sont validées dans l'application : entier dans une plage, date réelle au format `AAAA-MM-JJ`, ISBN valide, auteurs séparés par `|`, identifiant présent dans le campus. Fin de l'entrée standard lève `SaisieInterrompue` et l'application renvoie le code `2`. Les erreurs métier renvoient `1`, la réussite renvoie `0`.

## Vérification

Le programme `uincampus_bibliotheque_verification` exécute six cas indépendants dans un dossier temporaire : quota étudiant dépassé, retour d'un exemplaire non emprunté, échéance à zéro jour et lendemain à un jour, aller-retour des trois CSV avec emprunt en cours, refus d'un fichier invalide et recherches par titre, auteur et cote. Chaque cas affiche `OK` ou `ECHEC` et le programme renvoie `1` si au moins un cas échoue.
