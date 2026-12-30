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
#include <uincampus/campus.hpp>
#include <uincampus/erreurs.hpp>
#include <uincampus/version.hpp>

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <format>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using uin::bibliotheque::Bibliotheque;
using uin::bibliotheque::Cote;
using uin::bibliotheque::Emprunt;
using uin::bibliotheque::Exemplaire;
using uin::bibliotheque::Isbn;
using Jour = uin::bibliotheque::Emprunt::Jour;
using uin::bibliotheque::Ouvrage;
using uin::bibliotheque::RapportImport;
using uin::bibliotheque::TypeUsager;

namespace {

void journaliser(bool verbeux, const std::string& message) {
    if (verbeux) {
        std::cout << "[verbeux] " << message << '\n';
    }
}

std::string lire_ligne(std::string_view invite) {
    std::cout << invite;
    std::string ligne;
    if (!std::getline(std::cin, ligne)) {
        // Signale la fin de l'entrée pour que le programme puisse quitter proprement.
        throw uin::SaisieInterrompue{};
    }
    return ligne;
}

std::string lire_texte_non_vide(std::string_view invite) {
    while (true) {
        std::string ligne = lire_ligne(invite);
        if (ligne.find_first_not_of(" \t") != std::string::npos) {
            return ligne;
        }
        std::cout << " Ce champ est obligatoire.\n";
    }
}

std::optional<int> vers_entier(std::string_view texte) {
    std::istringstream flux{std::string{texte}};
    int valeur{};
    char reste{};
    // Refuse aussi un nombre suivi de caractères en trop ("12a").
    if (!(flux >> valeur) || (flux >> reste)) {
        return std::nullopt;
    }
    return valeur;
}

int lire_entier(std::string_view invite, int minimum, int maximum) {
    while (true) {
        const std::optional<int> valeur = vers_entier(lire_ligne(invite));
        if (!valeur) {
            std::cout << " Saisie invalide : entrez un nombre entier.\n";
        } else if (*valeur < minimum || *valeur > maximum) {
            std::cout << " La valeur doit etre comprise entre " << minimum << " et "
                      << maximum << ".\n";
        } else {
            return *valeur;
        }
    }
}

std::optional<Jour> vers_jour(std::string_view texte) {
    if (texte.size() != 10 || texte[4] != '-' || texte[7] != '-') {
        return std::nullopt;
    }
    for (std::size_t i = 0; i < texte.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (texte[i] < '0' || texte[i] > '9') {
            return std::nullopt;
        }
    }
    const std::optional<int> annee = vers_entier(texte.substr(0, 4));
    const std::optional<int> mois = vers_entier(texte.substr(5, 2));
    const std::optional<int> jour = vers_entier(texte.substr(8, 2));
    if (!annee || !mois || !jour) {
        return std::nullopt;
    }
    if (*mois < 1 || *mois > 12 || *jour < 1 || *jour > 31) {
        return std::nullopt;
    }
    const std::chrono::year_month_day date{
        std::chrono::year{*annee}, std::chrono::month{static_cast<unsigned>(*mois)},
        std::chrono::day{static_cast<unsigned>(*jour)}};
    // Rejette les dates qui n'existent pas, comme le 31 février.
    if (!date.ok()) {
        return std::nullopt;
    }
    return Jour{date};
}

Jour lire_date(std::string_view invite) {
    while (true) {
        const std::optional<Jour> jour = vers_jour(lire_ligne(invite));
        if (jour) {
            return *jour;
        }
        std::cout << " Date invalide : format attendu AAAA-MM-JJ (exemple 2026-12-25).\n";
    }
}

std::string date_en_texte(Jour jour) {
    const std::chrono::year_month_day date{jour};
    return std::format("{:04}-{:02}-{:02}", static_cast<int>(date.year()),
                       static_cast<unsigned>(date.month()),
                       static_cast<unsigned>(date.day()));
}

Isbn lire_isbn(std::string_view invite) {
    while (true) {
        const std::string texte = lire_texte_non_vide(invite);
        try {
            return Isbn{texte};
        } catch (const std::exception& e) {
            std::cout << " " << e.what() << '\n';
        }
    }
}

std::vector<std::string> lire_auteurs(std::string_view invite) {
    while (true) {
        const std::string texte = lire_texte_non_vide(invite);
        // Les auteurs sont séparés par '|' ; on découpe à la main.
        std::vector<std::string> auteurs;
        std::size_t debut = 0;
        while (true) {
            const std::size_t fin = texte.find('|', debut);
            if (fin == std::string::npos) {
                auteurs.push_back(texte.substr(debut));
                break;
            }
            auteurs.push_back(texte.substr(debut, fin - debut));
            debut = fin + 1;
        }
        const bool valide = std::all_of(
            auteurs.begin(), auteurs.end(), [](const std::string& auteur) {
                return auteur.find_first_not_of(" \t") != std::string::npos;
            });
        if (valide && !auteurs.empty()) {
            return auteurs;
        }
        std::cout << " Auteurs invalides : indiquez au moins un auteur, separes par |.\n";
    }
}

std::string auteurs_en_texte(const std::vector<std::string>& auteurs) {
    std::string texte;
    for (std::size_t i = 0; i < auteurs.size(); ++i) {
        if (i > 0) {
            texte += ", ";
        }
        texte += auteurs[i];
    }
    return texte;
}

void afficher_ouvrage(const Ouvrage& ouvrage) {
    std::cout << "  " << ouvrage.isbn().valeur() << " | " << ouvrage.titre() << " | "
              << auteurs_en_texte(ouvrage.auteurs()) << " | " << ouvrage.annee() << " | "
              << ouvrage.cote().valeur() << '\n';
}

std::string lire_usager_connu(const uin::Campus& campus) {
    while (true) {
        const std::string identifiant =
            lire_texte_non_vide("Identifiant de l'usager : ");
        if (uin::est_usager_connu(campus, identifiant)) {
            return identifiant;
        }
        std::cout << " Usager inconnu du campus : " << identifiant << '\n';
    }
}

// Contrôle croisé : après chargement, chaque emprunt doit désigner un usager du campus.
void verifier_emprunts_connus(const Bibliotheque& bibliotheque, const uin::Campus& campus,
                              const std::string& dossier) {
    for (const Emprunt& emprunt : bibliotheque.emprunts()) {
        if (!uin::est_usager_connu(campus, emprunt.id_usager())) {
            const std::string chemin =
                (std::filesystem::path(dossier) / "emprunts.csv").string();
            throw uin::FormatInvalide{chemin + " : usager inconnu : " +
                                      emprunt.id_usager()};
        }
    }
}

void action_ajouter_ouvrage(Bibliotheque& bibliotheque, bool verbeux) {
    const Isbn isbn = lire_isbn("ISBN : ");
    const std::string titre = lire_texte_non_vide("Titre : ");
    const std::vector<std::string> auteurs = lire_auteurs("Auteurs (separes par |) : ");
    const int annee = lire_entier("Annee (1450 a 2100) : ", 1450, 2100);
    const Cote cote{lire_texte_non_vide("Cote : ")};
    bibliotheque.ajouter_ouvrage(Ouvrage{isbn, titre, auteurs, annee, cote});
    journaliser(verbeux, "Ouvrage ajoute : " + isbn.valeur() + " - " + titre);
    std::cout << " Ouvrage ajoute.\n";
}

void action_ajouter_exemplaire(Bibliotheque& bibliotheque, bool verbeux) {
    const int numero = lire_entier("Numero d'inventaire : ", 1, 1000000000);
    const Isbn isbn = lire_isbn("ISBN de l'ouvrage : ");
    bibliotheque.ajouter_exemplaire(Exemplaire{numero, isbn});
    journaliser(verbeux, "Exemplaire ajoute : numero " + std::to_string(numero) +
                             " pour " + isbn.valeur());
    std::cout << " Exemplaire ajoute.\n";
}

void action_emprunter(Bibliotheque& bibliotheque, const uin::Campus& campus,
                      bool verbeux) {
    const std::string identifiant = lire_usager_connu(campus);
    // Le type d'usager vient du campus : on ne le demande pas à la saisie.
    const bool enseignant = uin::est_enseignant(campus, identifiant);
    const TypeUsager type = enseignant ? TypeUsager::Enseignant : TypeUsager::Etudiant;
    const int numero = lire_entier("Numero de l'exemplaire : ", 1, 1000000000);
    const Jour jour = lire_date("Date d'emprunt (AAAA-MM-JJ) : ");
    bibliotheque.emprunter(identifiant, type, numero, jour);
    journaliser(verbeux, "Emprunt : " + identifiant + " (" +
                             std::string{enseignant ? "enseignant" : "etudiant"} +
                             ") exemplaire " + std::to_string(numero) + " le " +
                             date_en_texte(jour));
    std::cout << " Emprunt enregistre pour " << uin::nom_usager(campus, identifiant)
              << " (" << (enseignant ? "enseignant" : "etudiant") << ").\n";
}

void action_rendre(Bibliotheque& bibliotheque, bool verbeux) {
    const int numero = lire_entier("Numero de l'exemplaire : ", 1, 1000000000);
    const Jour jour = lire_date("Date de retour (AAAA-MM-JJ) : ");
    const int jours = bibliotheque.rendre(numero, jour);
    journaliser(verbeux, "Retour : exemplaire " + std::to_string(numero) + " le " +
                             date_en_texte(jour) + ", " + std::to_string(jours) +
                             " jour(s) de suspension");
    std::cout << " Exemplaire rendu : " << jours << " jour(s) de suspension.\n";
}

void action_rechercher_titre(const Bibliotheque& bibliotheque, bool verbeux) {
    const std::string texte =
        lire_texte_non_vide("Texte a rechercher dans le titre : ");
    const std::vector<Ouvrage> resultats = uin::bibliotheque::rechercher_par_titre(
        bibliotheque, texte);
    if (resultats.empty()) {
        std::cout << " Aucun ouvrage trouve.\n";
    } else {
        for (const Ouvrage& ouvrage : resultats) {
            afficher_ouvrage(ouvrage);
        }
    }
    journaliser(verbeux, "Recherche par titre : " + texte + ", " +
                             std::to_string(resultats.size()) + " resultat(s)");
}

void action_rechercher_auteur(const Bibliotheque& bibliotheque, bool verbeux) {
    const std::string texte =
        lire_texte_non_vide("Texte a rechercher dans l'auteur : ");
    const std::vector<Ouvrage> resultats = uin::bibliotheque::rechercher_par_auteur(
        bibliotheque, texte);
    if (resultats.empty()) {
        std::cout << " Aucun ouvrage trouve.\n";
    } else {
        for (const Ouvrage& ouvrage : resultats) {
            afficher_ouvrage(ouvrage);
        }
    }
    journaliser(verbeux, "Recherche par auteur : " + texte + ", " +
                             std::to_string(resultats.size()) + " resultat(s)");
}

void action_rechercher_cote(const Bibliotheque& bibliotheque, bool verbeux) {
    const std::string texte =
        lire_texte_non_vide("Texte a rechercher dans la cote : ");
    const std::vector<Ouvrage> resultats = uin::bibliotheque::rechercher_par_cote(
        bibliotheque, texte);
    if (resultats.empty()) {
        std::cout << " Aucun ouvrage trouve.\n";
    } else {
        for (const Ouvrage& ouvrage : resultats) {
            afficher_ouvrage(ouvrage);
        }
    }
    journaliser(verbeux, "Recherche par cote : " + texte + ", " +
                             std::to_string(resultats.size()) + " resultat(s)");
}

void action_lister_retards(const Bibliotheque& bibliotheque, const uin::Campus& campus,
                           bool verbeux) {
    const Jour jour = lire_date("Date de reference (AAAA-MM-JJ) : ");
    const std::vector<Emprunt> retards = bibliotheque.lister_retards(jour);
    if (retards.empty()) {
        std::cout << " Aucun retard au " << date_en_texte(jour) << ".\n";
    } else {
        std::cout << " Retards au " << date_en_texte(jour) << " :\n";
        for (const Emprunt& emprunt : retards) {
            const auto jours = emprunt.jours_de_retard(jour).count();
            std::cout << "  " << emprunt.id_usager() << " ("
                      << uin::nom_usager(campus, emprunt.id_usager()) << ") | exemplaire "
                      << emprunt.numero_inventaire() << " | echeance "
                      << date_en_texte(emprunt.echeance()) << " | " << jours
                      << " jour(s) de retard\n";
        }
    }
    journaliser(verbeux, "Retards au " + date_en_texte(jour) + " : " +
                             std::to_string(retards.size()));
}

void action_rapport_catalogue(const Bibliotheque& bibliotheque, bool verbeux) {
    std::cout << " Rapport catalogue avec disponibilite :\n";
    for (const Ouvrage& ouvrage : bibliotheque.ouvrages()) {
        int total = 0;
        int disponibles = 0;
        for (const Exemplaire& exemplaire : bibliotheque.exemplaires()) {
            if (exemplaire.isbn() == ouvrage.isbn()) {
                ++total;
                if (exemplaire.disponible()) {
                    ++disponibles;
                }
            }
        }
        afficher_ouvrage(ouvrage);
        std::cout << "    exemplaires : " << disponibles << " disponible(s) / " << total
                  << '\n';
    }
    journaliser(verbeux, "Rapport catalogue : " +
                             std::to_string(bibliotheque.ouvrages().size()) +
                             " ouvrage(s)");
}

void action_rapport_emprunts(const Bibliotheque& bibliotheque, const uin::Campus& campus,
                             bool verbeux) {
    std::cout << " Rapport des emprunts en cours ("
              << bibliotheque.emprunts().size() << ") :\n";
    if (bibliotheque.emprunts().empty()) {
        std::cout << "  Aucun emprunt en cours.\n";
    }
    for (const Emprunt& emprunt : bibliotheque.emprunts()) {
        std::cout << "  " << emprunt.id_usager() << " ("
                  << uin::nom_usager(campus, emprunt.id_usager()) << ") | exemplaire "
                  << emprunt.numero_inventaire() << " | emprunte le "
                  << date_en_texte(emprunt.date_emprunt()) << " | echeance "
                  << date_en_texte(emprunt.echeance()) << '\n';
    }
    journaliser(verbeux, "Rapport emprunts : " +
                             std::to_string(bibliotheque.emprunts().size()));
}

void action_exporter(const Bibliotheque& bibliotheque, bool verbeux) {
    const std::string fichier =
        lire_texte_non_vide("Fichier d'export CSV pour tableur : ");
    uin::bibliotheque::exporter_ouvrages_tableur(bibliotheque, fichier);
    journaliser(verbeux, "Export tableur : " + fichier);
    std::cout << " Catalogue exporte dans " << fichier << ".\n";
}

void action_importer(Bibliotheque& bibliotheque, bool verbeux) {
    const std::string fichier = lire_texte_non_vide("Fichier CSV a importer : ");
    const RapportImport rapport = uin::bibliotheque::importer_ouvrages(
        bibliotheque, fichier);
    if (rapport.reussi()) {
        journaliser(verbeux, "Import CSV : " + fichier + ", " +
                                 std::to_string(rapport.nb_importes) + " ouvrage(s)");
        std::cout << " Import reussi : " << rapport.nb_importes << " ouvrage(s).\n";
    } else {
        std::cout << " Import refuse : aucun ouvrage importe.\n";
        for (const std::string& erreur : rapport.erreurs) {
            std::cout << "  " << erreur << '\n';
        }
    }
}

void action_sauvegarder(const Bibliotheque& bibliotheque, const std::string& dossier,
                        bool verbeux) {
    uin::bibliotheque::sauvegarder_csv(bibliotheque, dossier);
    journaliser(verbeux, "Sauvegarde CSV dans " + dossier);
    std::cout << " Donnees sauvegardees dans " << dossier << ".\n";
}

void afficher_menu() {
    std::cout << "\n=== Bibliotheque universitaire ===\n"
              << " 1. Ajouter un ouvrage\n"
              << " 2. Ajouter un exemplaire\n"
              << " 3. Emprunter\n"
              << " 4. Rendre\n"
              << " 5. Rechercher par titre\n"
              << " 6. Rechercher par auteur\n"
              << " 7. Rechercher par cote\n"
              << " 8. Lister les retards\n"
              << " 9. Rapport catalogue avec disponibilite\n"
              << "10. Rapport des emprunts en cours\n"
              << "11. Exporter le catalogue pour un tableur\n"
              << "12. Importer des ouvrages depuis un CSV\n"
              << "13. Sauvegarder les donnees\n"
              << "14. Quitter\n";
}

void menu(Bibliotheque& bibliotheque, const uin::Campus& campus,
          const std::string& dossier, bool verbeux) {
    while (true) {
        afficher_menu();
        const int choix = lire_entier("Choix (1 a 14) : ", 1, 14);
        if (choix == 14) {
            std::cout << " Au revoir.\n";
            return;
        }
        try {
            switch (choix) {
                case 1: action_ajouter_ouvrage(bibliotheque, verbeux); break;
                case 2: action_ajouter_exemplaire(bibliotheque, verbeux); break;
                case 3: action_emprunter(bibliotheque, campus, verbeux); break;
                case 4: action_rendre(bibliotheque, verbeux); break;
                case 5: action_rechercher_titre(bibliotheque, verbeux); break;
                case 6: action_rechercher_auteur(bibliotheque, verbeux); break;
                case 7: action_rechercher_cote(bibliotheque, verbeux); break;
                case 8: action_lister_retards(bibliotheque, campus, verbeux); break;
                case 9: action_rapport_catalogue(bibliotheque, verbeux); break;
                case 10: action_rapport_emprunts(bibliotheque, campus, verbeux); break;
                case 11: action_exporter(bibliotheque, verbeux); break;
                case 12: action_importer(bibliotheque, verbeux); break;
                case 13: action_sauvegarder(bibliotheque, dossier, verbeux); break;
                default: break;
            }
        } catch (const uin::SaisieInterrompue&) {
            throw;
        } catch (const std::exception& e) {
            // Une erreur métier n'arrête pas le menu : on affiche et on continue.
            std::cout << " Erreur : " << e.what() << '\n';
        }
    }
}

void afficher_aide(std::string_view programme) {
    std::cout << "Usage : " << programme << " --campus FICHIER --donnees DOSSIER [options]\n"
              << "Options :\n"
              << "  --campus FICHIER   fichier CSV du socle (etudiants, enseignants)\n"
              << "  --donnees DOSSIER  dossier contenant ouvrages.csv, exemplaires.csv et emprunts.csv\n"
              << "  --verbeux          affiche le detail des operations\n"
              << "  --aide             affiche cette aide\n"
              << "  --version          affiche la version\n";
}

int analyser_options(int argc, char* argv[], std::string& campus, std::string& donnees,
                     bool& verbeux, bool& aide, bool& version) {
    for (int i = 1; i < argc; ++i) {
        const std::string argument = argv[i];
        if (argument == "--aide") {
            aide = true;
        } else if (argument == "--version") {
            version = true;
        } else if (argument == "--verbeux") {
            verbeux = true;
        } else if (argument == "--campus" || argument == "--donnees") {
            // Ces options attendent leur valeur dans l'argument suivant.
            if (i + 1 >= argc) {
                std::cerr << "Erreur : argument manquant pour " << argument << '\n';
                return 1;
            }
            ++i;
            if (argument == "--campus") {
                campus = argv[i];
            } else {
                donnees = argv[i];
            }
        } else {
            std::cerr << "Erreur : option inconnue : " << argument << '\n';
            std::cerr << "Utilisez --aide pour afficher les options.\n";
            return 1;
        }
    }
    return 0;
}

}

int main(int argc, char* argv[]) {
    std::string campus_fichier;
    std::string donnees_dossier;
    bool verbeux = false;
    bool aide = false;
    bool version = false;
    const int code_options = analyser_options(argc, argv, campus_fichier,
                                              donnees_dossier, verbeux, aide, version);
    if (code_options != 0) {
        return code_options;
    }
    if (aide) {
        afficher_aide(argv[0]);
        return 0;
    }
    if (version) {
        std::cout << "uin-bibliotheque " << uin::version() << '\n';
        return 0;
    }
    if (campus_fichier.empty()) {
        std::cerr << "Erreur : option --campus obligatoire.\n";
        return 1;
    }
    if (donnees_dossier.empty()) {
        std::cerr << "Erreur : option --donnees obligatoire.\n";
        return 1;
    }
    try {
        journaliser(verbeux, "Chargement du campus : " + campus_fichier);
        const uin::Campus campus = uin::charger_campus_csv(campus_fichier);
        journaliser(verbeux, "Chargement des donnees : " + donnees_dossier);
        Bibliotheque bibliotheque = uin::bibliotheque::charger_csv(donnees_dossier);
        verifier_emprunts_connus(bibliotheque, campus, donnees_dossier);
        journaliser(verbeux, "Campus : " + std::to_string(campus.usagers.size()) +
                                 " usagers, " +
                                 std::to_string(bibliotheque.ouvrages().size()) +
                                 " ouvrages, " +
                                 std::to_string(bibliotheque.exemplaires().size()) +
                                 " exemplaires, " +
                                 std::to_string(bibliotheque.emprunts().size()) +
                                 " emprunts");
        menu(bibliotheque, campus, donnees_dossier, verbeux);
        return 0;
    } catch (const uin::SaisieInterrompue& e) {
        std::cerr << "\n" << e.what() << '\n';
        return 2;
    } catch (const uin::ErreurUIN& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Erreur inattendue : " << e.what() << '\n';
        return 1;
    }
}
