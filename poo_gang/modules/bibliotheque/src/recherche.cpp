#include <uincampus/bibliotheque/recherche.hpp>

#include <algorithm>
#include <cctype>
#include <functional>
#include <iterator>

namespace uin::bibliotheque {

namespace {

std::string en_minuscules(std::string texte) {
    std::transform(texte.begin(), texte.end(), texte.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return texte;
}

// Vrai si "motif" apparait dans "texte", sans tenir compte de la casse.
bool contient(const std::string& texte, const std::string& motif) {
    return en_minuscules(texte).find(en_minuscules(motif)) != std::string::npos;
}

// Garde les ouvrages pour lesquels "convient" est vrai.
std::vector<Ouvrage> filtrer(const Bibliotheque& bibliotheque,
                             const std::function<bool(const Ouvrage&)>& convient) {
    std::vector<Ouvrage> resultat;
    std::copy_if(bibliotheque.ouvrages().begin(), bibliotheque.ouvrages().end(),
                 std::back_inserter(resultat), convient);
    return resultat;
}

}  // namespace

std::vector<Ouvrage> rechercher_par_titre(const Bibliotheque& bibliotheque,
                                          const std::string& texte) {
    return filtrer(bibliotheque,
                   [&](const Ouvrage& o) { return contient(o.titre(), texte); });
}

std::vector<Ouvrage> rechercher_par_auteur(const Bibliotheque& bibliotheque,
                                           const std::string& texte) {
    return filtrer(bibliotheque, [&](const Ouvrage& o) {
        return std::any_of(o.auteurs().begin(), o.auteurs().end(),
                           [&](const std::string& auteur) { return contient(auteur, texte); });
    });
}

std::vector<Ouvrage> rechercher_par_cote(const Bibliotheque& bibliotheque,
                                         const std::string& texte) {
    return filtrer(bibliotheque,
                   [&](const Ouvrage& o) { return contient(o.cote().valeur(), texte); });
}

}  // namespace uin::bibliotheque
