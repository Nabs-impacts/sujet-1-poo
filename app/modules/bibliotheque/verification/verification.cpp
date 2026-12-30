#include <uincampus/bibliotheque/bibliotheque.hpp>
#include <uincampus/bibliotheque/cote.hpp>
#include <uincampus/bibliotheque/emprunt.hpp>
#include <uincampus/bibliotheque/erreurs.hpp>
#include <uincampus/bibliotheque/exemplaire.hpp>
#include <uincampus/bibliotheque/isbn.hpp>
#include <uincampus/bibliotheque/ouvrage.hpp>
#include <uincampus/bibliotheque/persistance_csv.hpp>
#include <uincampus/bibliotheque/recherche.hpp>
#include <uincampus/bibliotheque/regle_emprunt.hpp>

#include <chrono>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using uin::bibliotheque::Bibliotheque;
using uin::bibliotheque::Cote;
using uin::bibliotheque::Emprunt;
using uin::bibliotheque::ErreurBibliotheque;
using uin::bibliotheque::Exemplaire;
using uin::bibliotheque::Isbn;
using uin::bibliotheque::Ouvrage;
using uin::bibliotheque::TypeUsager;
using Jour = uin::bibliotheque::Emprunt::Jour;

namespace {

Jour jour(int annee, int mois, int numero_jour) {
    const std::chrono::year_month_day date{
        std::chrono::year{annee}, std::chrono::month{static_cast<unsigned>(mois)},
        std::chrono::day{static_cast<unsigned>(numero_jour)}};
    return Jour{date};
}

std::filesystem::path racine_temporaire() {
    return std::filesystem::temp_directory_path() /
           "uincampus_bibliotheque_verification";
}

// Quota étudiant = 3 : le 4e emprunt doit échouer avec QuotaDepasse.
bool verifier_quota() {
    try {
        Bibliotheque bibliotheque;
        const Isbn isbn{"9780131103627"};
        bibliotheque.ajouter_ouvrage(
            Ouvrage{isbn, "Titre quota", {"Auteur"}, 2020, Cote{"005 QUO"}});
        for (int numero = 1; numero <= 4; ++numero) {
            bibliotheque.ajouter_exemplaire(Exemplaire{numero, isbn});
        }
        const Jour depart = jour(2026, 3, 1);
        for (int numero = 1; numero <= 3; ++numero) {
            bibliotheque.emprunter("UIN-2026-001", TypeUsager::Etudiant, numero,
                                   depart);
        }
        try {
            bibliotheque.emprunter("UIN-2026-001", TypeUsager::Etudiant, 4, depart);
            return false;
        } catch (const uin::bibliotheque::QuotaDepasse&) {
            return true;
        } catch (const std::exception&) {
            return false;
        }
    } catch (const std::exception&) {
        return false;
    }
}

bool verifier_retour_non_emprunte() {
    try {
        Bibliotheque bibliotheque;
        const Isbn isbn{"9780131103627"};
        bibliotheque.ajouter_ouvrage(
            Ouvrage{isbn, "Titre non emprunte", {"Auteur"}, 2020, Cote{"005 NON"}});
        bibliotheque.ajouter_exemplaire(Exemplaire{1, isbn});
        try {
            bibliotheque.rendre(1, jour(2026, 3, 10));
            return false;
        } catch (const uin::bibliotheque::ElementInconnu&) {
            return true;
        } catch (const std::exception&) {
            return false;
        }
    } catch (const std::exception&) {
        return false;
    }
}

// Rendu le jour de l'échéance : 0 jour de retard, le lendemain : 1.
bool verifier_echeance() {
    try {
        Bibliotheque bibliotheque;
        const Isbn isbn{"9780131103627"};
        bibliotheque.ajouter_ouvrage(
            Ouvrage{isbn, "Titre echeance", {"Auteur"}, 2020, Cote{"005 ECH"}});
        bibliotheque.ajouter_exemplaire(Exemplaire{1, isbn});

        const Jour depart = jour(2026, 2, 1);
        bibliotheque.emprunter("UIN-2026-001", TypeUsager::Etudiant, 1, depart);
        const int jours_echeance = bibliotheque.rendre(1, jour(2026, 2, 15));
        if (jours_echeance != 0) {
            return false;
        }

        bibliotheque.emprunter("UIN-2026-001", TypeUsager::Etudiant, 1, depart);
        const int jours_lendemain = bibliotheque.rendre(1, jour(2026, 2, 16));
        return jours_lendemain == 1;
    } catch (const std::exception&) {
        return false;
    }
}

// Vérifie que les trois fichiers CSV suffisent à reconstruire l'état complet.
bool verifier_aller_retour() {
    try {
        const std::filesystem::path dossier = racine_temporaire() / "aller_retour";
        std::error_code erreur;
        std::filesystem::remove_all(dossier, erreur);

        Bibliotheque bibliotheque;
        const Isbn isbn{"9780131103627"};
        bibliotheque.ajouter_ouvrage(
            Ouvrage{isbn, "Titre aller-retour", {"Auteur Test"}, 2020, Cote{"005 ALL"}});
        bibliotheque.ajouter_exemplaire(Exemplaire{1, isbn});
        bibliotheque.ajouter_exemplaire(Exemplaire{2, isbn});
        const Jour depart = jour(2026, 4, 1);
        bibliotheque.emprunter("UIN-2026-001", TypeUsager::Etudiant, 1, depart);

        uin::bibliotheque::sauvegarder_csv(bibliotheque, dossier.string());
        if (!std::filesystem::exists(dossier / "ouvrages.csv") ||
            !std::filesystem::exists(dossier / "exemplaires.csv") ||
            !std::filesystem::exists(dossier / "emprunts.csv")) {
            return false;
        }

        const Bibliotheque rechargee =
            uin::bibliotheque::charger_csv(dossier.string());
        if (rechargee.ouvrages().size() != 1 ||
            rechargee.exemplaires().size() != 2 ||
            rechargee.emprunts().size() != 1) {
            return false;
        }

        const Ouvrage& ouvrage = rechargee.ouvrages()[0];
        if (ouvrage.isbn().valeur() != isbn.valeur() ||
            ouvrage.titre() != "Titre aller-retour" ||
            ouvrage.auteurs().size() != 1 ||
            ouvrage.auteurs()[0] != "Auteur Test" || ouvrage.annee() != 2020 ||
            ouvrage.cote().valeur() != "005 ALL") {
            return false;
        }

        const Emprunt& emprunt = rechargee.emprunts()[0];
        if (emprunt.numero_inventaire() != 1 ||
            emprunt.id_usager() != "UIN-2026-001" ||
            emprunt.date_emprunt() != depart ||
            emprunt.echeance() != depart + std::chrono::days{14}) {
            return false;
        }
        if (rechargee.exemplaires()[0].disponible() ||
            !rechargee.exemplaires()[1].disponible()) {
            return false;
        }
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

// Une clé ISBN fausse doit bloquer le chargement avec le nom du fichier fautif.
bool verifier_fichier_invalide() {
    try {
        const std::filesystem::path dossier = racine_temporaire() / "fichier_invalide";
        std::error_code erreur;
        std::filesystem::remove_all(dossier, erreur);
        std::filesystem::create_directories(dossier, erreur);
        if (erreur) {
            return false;
        }

        {
            std::ofstream ouvrages(dossier / "ouvrages.csv");
            if (!ouvrages) {
                return false;
            }
            ouvrages << "isbn;titre;auteurs;annee;cote\n";
            ouvrages << "9780131103628;Titre invalide;Auteur;2020;005 INV\n";
        }
        {
            std::ofstream exemplaires(dossier / "exemplaires.csv");
            if (!exemplaires) {
                return false;
            }
            exemplaires << "numero;isbn\n";
        }
        {
            std::ofstream emprunts(dossier / "emprunts.csv");
            if (!emprunts) {
                return false;
            }
            emprunts << "id_usager;numero_exemplaire;date_emprunt;duree_jours\n";
        }

        try {
            const Bibliotheque rechargee =
                uin::bibliotheque::charger_csv(dossier.string());
            static_cast<void>(rechargee);
            return false;
        } catch (const ErreurBibliotheque& e) {
            return std::string{e.what()}.find("ouvrages.csv") != std::string::npos;
        } catch (const std::exception&) {
            return false;
        }
    } catch (const std::exception&) {
        return false;
    }
}

// Recherche partielle, sans tenir compte de la casse.
bool verifier_recherche() {
    try {
        Bibliotheque bibliotheque;
        bibliotheque.ajouter_ouvrage(Ouvrage{Isbn{"9780131103627"}, "Le langage C",
                                             {"Brian W. Kernighan"}, 1988,
                                             Cote{"005.133 KER"}});
        bibliotheque.ajouter_ouvrage(Ouvrage{Isbn{"9782070360024"}, "Le Petit Prince",
                                             {"Antoine de Saint-Exupéry"}, 1943,
                                             Cote{"843 SAI"}});

        const std::vector<Ouvrage> par_titre =
            uin::bibliotheque::rechercher_par_titre(bibliotheque, "LANGAGE");
        const std::vector<Ouvrage> par_auteur =
            uin::bibliotheque::rechercher_par_auteur(bibliotheque, "saint-exup");
        const std::vector<Ouvrage> par_cote =
            uin::bibliotheque::rechercher_par_cote(bibliotheque, "843");

        return par_titre.size() == 1 &&
               par_titre[0].isbn().valeur() == "9780131103627" &&
               par_auteur.size() == 1 &&
               par_auteur[0].isbn().valeur() == "9782070360024" &&
               par_cote.size() == 1 && par_cote[0].isbn().valeur() == "9782070360024";
    } catch (const std::exception&) {
        return false;
    }
}

bool afficher_resultat(const std::string& nom, bool reussi) {
    std::cout << (reussi ? "OK" : "ECHEC") << " : " << nom << '\n';
    return reussi;
}

}

int main() {
    try {
        std::error_code erreur;
        std::filesystem::remove_all(racine_temporaire(), erreur);

        bool tout_ok = true;
        tout_ok = afficher_resultat("emprunt au-dela du quota refuse",
                                    verifier_quota()) &&
                   tout_ok;
        tout_ok = afficher_resultat("retour d'un exemplaire non emprunte refuse",
                                    verifier_retour_non_emprunte()) &&
                   tout_ok;
        tout_ok = afficher_resultat("retour le jour de l'echeance et le lendemain",
                                    verifier_echeance()) &&
                   tout_ok;
        tout_ok = afficher_resultat("aller-retour des trois fichiers CSV avec emprunt",
                                    verifier_aller_retour()) &&
                   tout_ok;
        tout_ok = afficher_resultat("fichier invalide refuse", verifier_fichier_invalide()) &&
                   tout_ok;
        tout_ok = afficher_resultat("recherche par titre, auteur et cote",
                                    verifier_recherche()) &&
                   tout_ok;

        std::filesystem::remove_all(racine_temporaire(), erreur);
        return tout_ok ? 0 : 1;
    } catch (const std::exception& e) {
        std::cerr << "ECHEC inattendu : " << e.what() << '\n';
        return 1;
    }
}
