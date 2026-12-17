#pragma once

#include <string>
#include <vector>

#include <uincampus/bibliotheque/bibliotheque.hpp>
#include <uincampus/bibliotheque/ouvrage.hpp>

namespace uin::bibliotheque {

// Recherche partielle (le texte cherche peut etre un morceau du mot),
// insensible a la casse (lettres ASCII). Ne modifie jamais la bibliotheque.

[[nodiscard]] std::vector<Ouvrage> rechercher_par_titre(const Bibliotheque& bibliotheque,
                                                        const std::string& texte);

[[nodiscard]] std::vector<Ouvrage> rechercher_par_auteur(const Bibliotheque& bibliotheque,
                                                         const std::string& texte);

[[nodiscard]] std::vector<Ouvrage> rechercher_par_cote(const Bibliotheque& bibliotheque,
                                                       const std::string& texte);

}  // namespace uin::bibliotheque

