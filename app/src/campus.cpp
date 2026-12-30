#include <uincampus/campus.hpp>

#include <algorithm>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <utility>

#include <uincampus/erreurs.hpp>

namespace uin {

namespace {

const std::string BOM = "\xEF\xBB\xBF";  // préfixe UTF-8 ajouté par certains tableurs

std::vector<std::string> decouper(const std::string& ligne) {
    std::vector<std::string> champs;
    std::istringstream flux(ligne);
    std::string champ;
    while (std::getline(flux, champ, ';')) {
        champs.push_back(champ);
    }
    // getline ignore le dernier champ vide après un ';' final.
    if (!ligne.empty() && ligne.back() == ';') {
        champs.push_back("");
    }
    return champs;
}

Grade grade_depuis_texte(const std::string& texte) {
    if (texte == "Assistant") {
        return Grade::Assistant;
    }
    if (texte == "MaitreAssistant") {
        return Grade::MaitreAssistant;
    }
    if (texte == "MaitreDeConferences") {
        return Grade::MaitreDeConferences;
    }
    if (texte == "Professeur") {
        return Grade::Professeur;
    }
    throw std::invalid_argument("grade inconnu : " + texte);
}

}

bool est_usager_connu(const Campus& campus, const std::string& identifiant) {
    return std::any_of(campus.usagers.begin(), campus.usagers.end(),
                       [&](const UsagerCampus& usager) {
                           return usager.identifiant == identifiant;
                       });
}

bool est_enseignant(const Campus& campus, const std::string& identifiant) {
    // On retrouve d'abord l'usager, puis on vérifie son rôle.
    const auto it = std::find_if(campus.usagers.begin(), campus.usagers.end(),
                                 [&](const UsagerCampus& usager) {
                                     return usager.identifiant == identifiant;
                                 });
    return it != campus.usagers.end() && it->est_enseignant;
}

std::string nom_usager(const Campus& campus, const std::string& identifiant) {
    const auto it = std::find_if(campus.usagers.begin(), campus.usagers.end(),
                                 [&](const UsagerCampus& usager) {
                                     return usager.identifiant == identifiant;
                                 });
    if (it == campus.usagers.end()) {
        return "inconnu";
    }
    return it->nom_complet;
}

Campus charger_campus_csv(const std::string& chemin) {
    std::ifstream fichier(chemin);
    if (!fichier) {
        throw ErreurFichier{chemin + " : impossible d'ouvrir le fichier"};
    }

    std::string ligne;
    if (!std::getline(fichier, ligne)) {
        throw FormatInvalide{chemin + " : fichier vide"};
    }
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();  // fichier écrit sous Windows
    }
    if (ligne.starts_with(BOM)) {
        ligne.erase(0, BOM.size());
    }
    constexpr std::string_view entete = "type;identifiant;nom;prenom;grade;specialite";
    if (ligne != entete) {
        throw FormatInvalide{chemin + ", ligne 1 : en-tête attendu '" +
                             std::string{entete} + "'"};
    }

    Campus campus;
    std::size_t numero = 1;
    while (std::getline(fichier, ligne)) {
        ++numero;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        if (ligne.empty()) {
            continue;
        }
        try {
            const std::vector<std::string> champs = decouper(ligne);
            if (champs.size() != 6) {
                throw std::invalid_argument("nombre de champs incorrect (attendu 6)");
            }
            const std::string& type = champs[0];
            const std::string& identifiant = champs[1];
            if (est_usager_connu(campus, identifiant)) {
                throw std::invalid_argument("identifiant en double : " + identifiant);
            }
            if (type == "etudiant") {
                if (!Matricule::estValide(identifiant)) {
                    throw std::invalid_argument("matricule invalide : " + identifiant);
                }
                Etudiant etudiant{Identite{Matricule{identifiant}, champs[2], champs[3]}};
                const std::string nom_complet = etudiant.nomComplet();
                campus.etudiants.push_back(std::move(etudiant));
                campus.usagers.push_back(
                    UsagerCampus{identifiant, nom_complet, false});
            } else if (type == "enseignant") {
                Enseignant enseignant{EtatCivil{champs[2], champs[3]},
                                      grade_depuis_texte(champs[4]), champs[5]};
                const std::string nom_complet = enseignant.nomComplet();
                campus.enseignants.push_back(std::move(enseignant));
                campus.usagers.push_back(
                    UsagerCampus{identifiant, nom_complet, true});
            } else {
                throw std::invalid_argument("type d'usager inconnu : " + type);
            }
        } catch (const std::exception& e) {
            // On ajoute le fichier et la ligne pour rendre l'erreur exploitable.
            throw FormatInvalide{chemin + ", ligne " + std::to_string(numero) + " : " +
                                 e.what()};
        }
    }
    return campus;
}

}
