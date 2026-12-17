#pragma once

#include <string>
#include <vector>

#include <uincampus/bibliotheque/bibliotheque.hpp>

namespace uin::bibliotheque {

/// Resultat d'un import : soit tout est importe, soit rien (la liste d'erreurs dit pourquoi).
struct RapportImport {
    int nb_importes = 0;
    std::vector<std::string> erreurs;  // ex. : "ligne 4 : ISBN invalide"

    [[nodiscard]] bool reussi() const noexcept { return erreurs.empty(); }
};

/// Sauvegarde la bibliotheque dans un dossier : ouvrages.csv, exemplaires.csv, emprunts.csv.
/// Sauvegarde sure : chaque fichier est ecrit dans un fichier temporaire puis renomme,
/// donc un echec ne detruit jamais l'ancien fichier.
/// @throws ErreurBibliotheque si une valeur contient ';' ou '|', ou si l'ecriture echoue.
void sauvegarder_csv(const Bibliotheque& bibliotheque, const std::string& dossier);

/// Recharge une bibliotheque depuis un dossier cree par sauvegarder_csv.
/// @throws ErreurBibliotheque avec le fichier, la ligne et la cause si une donnee est
///         invalide ou incoherente.
[[nodiscard]] Bibliotheque charger_csv(const std::string& dossier);

/// Exporte le catalogue pour un tableur francais (BOM UTF-8, separateur ';').
/// @throws ErreurBibliotheque si l'ecriture echoue.
void exporter_ouvrages_tableur(const Bibliotheque& bibliotheque, const std::string& fichier);

/// Importe des ouvrages depuis un CSV (isbn;titre;auteurs;annee;cote).
/// Tout ou rien : si une ligne est invalide, rien n'est importe.
/// @throws ErreurBibliotheque si le fichier est illisible.
[[nodiscard]] RapportImport importer_ouvrages(Bibliotheque& bibliotheque,
                                              const std::string& fichier);

}  // namespace uin::bibliotheque
