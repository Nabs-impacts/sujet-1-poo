#include <uincampus/bibliotheque/persistance_csv.hpp>

#include <chrono>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <sstream>

namespace uin::bibliotheque {

namespace {

using Jour = Emprunt::Jour;  // std::chrono::sys_days

constexpr char SEPARATEUR = ';';
constexpr char SEPARATEUR_AUTEURS = '|';
const std::string BOM = "\xEF\xBB\xBF";  // marque que Excel lit pour reconnaitre l'UTF-8

// ---------- Outils de texte ----------

std::vector<std::string> decouper(const std::string& ligne, char separateur) {
    std::vector<std::string> champs;
    std::stringstream flux(ligne);
    std::string champ;
    while (std::getline(flux, champ, separateur)) {
        champs.push_back(champ);
    }
    if (!ligne.empty() && ligne.back() == separateur) {
        champs.push_back("");  // dernier champ vide
    }
    return champs;
}

std::string joindre(const std::vector<std::string>& mots, const std::string& separateur) {
    std::string resultat;
    for (std::size_t i = 0; i < mots.size(); ++i) {
        if (i > 0) {
            resultat += separateur;
        }
        resultat += mots[i];
    }
    return resultat;
}

// Refuse un texte qui casserait le format CSV.
const std::string& champ_sur(const std::string& texte) {
    if (texte.find_first_of(";|\n\r") != std::string::npos) {
        throw ErreurBibliotheque{
            "valeur impossible a sauvegarder (caractere interdit ; | ou retour a la ligne) : " +
            texte};
    }
    return texte;
}

int vers_entier(const std::string& texte) {
    try {
        std::size_t fin = 0;
        const int valeur = std::stoi(texte, &fin);
        if (fin != texte.size()) {
            throw std::invalid_argument("reste du texte");
        }
        return valeur;
    } catch (const std::exception&) {
        throw DonneeInvalide{"nombre invalide : '" + texte + "'"};
    }
}

// ---------- Dates au format AAAA-MM-JJ ----------

Jour vers_jour(const std::string& texte) {
    if (texte.size() != 10 || texte[4] != '-' || texte[7] != '-') {
        throw DonneeInvalide{"date invalide (attendu AAAA-MM-JJ) : '" + texte + "'"};
    }
    const int annee = vers_entier(texte.substr(0, 4));
    const int mois = vers_entier(texte.substr(5, 2));
    const int jour = vers_entier(texte.substr(8, 2));

    const std::chrono::year_month_day date{std::chrono::year{annee},
                                           std::chrono::month{static_cast<unsigned>(mois)},
                                           std::chrono::day{static_cast<unsigned>(jour)}};
    if (!date.ok()) {
        throw DonneeInvalide{"date inexistante : '" + texte + "'"};
    }
    return Jour{date};
}

std::string jour_en_texte(Jour jour) {
    const std::chrono::year_month_day date{jour};
    return std::format("{:04}-{:02}-{:02}", static_cast<int>(date.year()),
                       static_cast<unsigned>(date.month()), static_cast<unsigned>(date.day()));
}

// ---------- Lecture de fichiers ----------

std::vector<std::string> lire_lignes(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurBibliotheque{chemin + " : impossible d'ouvrir le fichier"};
    }

    std::vector<std::string> lignes;
    std::string ligne;
    while (std::getline(fichier, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();  // fichiers ecrits sous Windows
        }
        lignes.push_back(ligne);
    }
    if (!lignes.empty() && lignes[0].starts_with(BOM)) {
        lignes[0].erase(0, BOM.size());
    }
    return lignes;
}

// Lit un fichier CSV (la 1re ligne est l'en-tete) et appelle "traiter" pour chaque ligne.
// Toute erreur est relancee avec le nom du fichier et le numero de ligne.
void traiter_lignes(const std::string& chemin, std::size_t nb_champs,
                    const std::function<void(const std::vector<std::string>&)>& traiter) {
    const std::vector<std::string> lignes = lire_lignes(chemin);
    for (std::size_t i = 1; i < lignes.size(); ++i) {
        if (lignes[i].empty()) {
            continue;
        }
        try {
            const std::vector<std::string> champs = decouper(lignes[i], SEPARATEUR);
            if (champs.size() != nb_champs) {
                throw DonneeInvalide{"nombre de champs incorrect (attendu " +
                                     std::to_string(nb_champs) + ")"};
            }
            traiter(champs);
        } catch (const std::exception& e) {
            throw ErreurBibliotheque{chemin + ", ligne " + std::to_string(i + 1) + " : " +
                                     e.what()};
        }
    }
}

// ---------- Ecriture sure ----------

// Ecrit dans "chemin.tmp" puis renomme : l'ancien fichier reste intact en cas d'echec.
void ecrire_fichier_sur(const std::string& chemin, const std::string& contenu) {
    const std::string temporaire = chemin + ".tmp";
    std::error_code erreur;

    bool ecriture_reussie = false;
    {
        std::ofstream sortie(temporaire, std::ios::binary);
        sortie << contenu;
        sortie.flush();
        ecriture_reussie = static_cast<bool>(sortie);
    }
    if (!ecriture_reussie) {
        std::filesystem::remove(temporaire, erreur);
        throw ErreurBibliotheque{chemin + " : ecriture impossible"};
    }

    std::filesystem::rename(temporaire, chemin, erreur);
    if (erreur) {
        std::filesystem::remove(temporaire, erreur);
        throw ErreurBibliotheque{chemin + " : remplacement du fichier impossible"};
    }
}

std::string chemin_dans(const std::string& dossier, const std::string& nom_fichier) {
    return (std::filesystem::path(dossier) / nom_fichier).string();
}

// ---------- Conversion ligne CSV -> ouvrage ----------

Ouvrage ouvrage_depuis_champs(const std::vector<std::string>& champs) {
    return Ouvrage{Isbn{champs[0]}, champs[1], decouper(champs[2], SEPARATEUR_AUTEURS),
                   vers_entier(champs[3]), Cote{champs[4]}};
}

}  // namespace

// ================= Sauvegarde =================

void sauvegarder_csv(const Bibliotheque& bibliotheque, const std::string& dossier) {
    // 1) On construit tout le texte d'abord : si une valeur est interdite,
    //    on s'arrete avant d'avoir touche a un seul fichier.
    std::ostringstream ouvrages;
    ouvrages << "isbn;titre;auteurs;annee;cote\n";
    for (const Ouvrage& o : bibliotheque.ouvrages()) {
        for (const std::string& auteur : o.auteurs()) {
            champ_sur(auteur);
        }
        ouvrages << o.isbn().valeur() << SEPARATEUR << champ_sur(o.titre()) << SEPARATEUR
                 << joindre(o.auteurs(), std::string(1, SEPARATEUR_AUTEURS)) << SEPARATEUR
                 << o.annee() << SEPARATEUR << champ_sur(o.cote().valeur()) << '\n';
    }

    std::ostringstream exemplaires;
    exemplaires << "numero;isbn\n";
    for (const Exemplaire& e : bibliotheque.exemplaires()) {
        exemplaires << e.numero() << SEPARATEUR << e.isbn().valeur() << '\n';
    }

    std::ostringstream emprunts;
    emprunts << "id_usager;numero_exemplaire;date_emprunt;duree_jours\n";
    for (const Emprunt& e : bibliotheque.emprunts()) {
        const auto duree = (e.echeance() - e.date_emprunt()).count();
        emprunts << champ_sur(e.id_usager()) << SEPARATEUR << e.numero_inventaire() << SEPARATEUR
                 << jour_en_texte(e.date_emprunt()) << SEPARATEUR << duree << '\n';
    }

    // 2) On ecrit ensuite.
    std::filesystem::create_directories(dossier);
    ecrire_fichier_sur(chemin_dans(dossier, "ouvrages.csv"), ouvrages.str());
    ecrire_fichier_sur(chemin_dans(dossier, "exemplaires.csv"), exemplaires.str());
    ecrire_fichier_sur(chemin_dans(dossier, "emprunts.csv"), emprunts.str());
}

// ================= Chargement =================

Bibliotheque charger_csv(const std::string& dossier) {
    Bibliotheque bibliotheque;

    traiter_lignes(chemin_dans(dossier, "ouvrages.csv"), 5,
                   [&](const std::vector<std::string>& c) {
                       bibliotheque.ajouter_ouvrage(ouvrage_depuis_champs(c));
                   });

    traiter_lignes(chemin_dans(dossier, "exemplaires.csv"), 2,
                   [&](const std::vector<std::string>& c) {
                       bibliotheque.ajouter_exemplaire(Exemplaire{vers_entier(c[0]), Isbn{c[1]}});
                   });

    traiter_lignes(chemin_dans(dossier, "emprunts.csv"), 4,
                   [&](const std::vector<std::string>& c) {
                       bibliotheque.ajouter_emprunt(Emprunt{vers_entier(c[1]), c[0],
                                                            vers_jour(c[2]),
                                                            std::chrono::days{vers_entier(c[3])}});
                   });

    return bibliotheque;
}

// ================= Export tableur =================

void exporter_ouvrages_tableur(const Bibliotheque& bibliotheque, const std::string& fichier) {
    std::ostringstream texte;
    texte << BOM << "ISBN;Titre;Auteurs;Annee;Cote\n";
    for (const Ouvrage& o : bibliotheque.ouvrages()) {
        texte << o.isbn().valeur() << SEPARATEUR << champ_sur(o.titre()) << SEPARATEUR
              << champ_sur(joindre(o.auteurs(), ", ")) << SEPARATEUR << o.annee()
              << SEPARATEUR << champ_sur(o.cote().valeur()) << '\n';
    }
    ecrire_fichier_sur(fichier, texte.str());
}

// ================= Import =================

RapportImport importer_ouvrages(Bibliotheque& bibliotheque, const std::string& fichier) {
    const std::vector<std::string> lignes = lire_lignes(fichier);

    // On travaille sur une copie : la vraie bibliotheque n'est touchee que si tout est valide.
    Bibliotheque copie = bibliotheque;
    RapportImport rapport;

    for (std::size_t i = 1; i < lignes.size(); ++i) {
        if (lignes[i].empty()) {
            continue;
        }
        try {
            const std::vector<std::string> champs = decouper(lignes[i], SEPARATEUR);
            if (champs.size() != 5) {
                throw DonneeInvalide{"nombre de champs incorrect (attendu 5)"};
            }
            copie.ajouter_ouvrage(ouvrage_depuis_champs(champs));  // detecte aussi les doublons
            ++rapport.nb_importes;
        } catch (const std::exception& e) {
            rapport.erreurs.push_back("ligne " + std::to_string(i + 1) + " : " + e.what());
        }
    }

    if (rapport.reussi()) {
        bibliotheque = copie;
    } else {
        rapport.nb_importes = 0;  // rien n'a ete importe
    }
    return rapport;
}

}  // namespace uin::bibliotheque
