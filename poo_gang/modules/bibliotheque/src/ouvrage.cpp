#include <uincampus/bibliotheque/ouvrage.hpp>

#include <utility>

#include <uincampus/bibliotheque/erreurs.hpp>

namespace uin::bibliotheque {

Ouvrage::Ouvrage(Isbn isbn, std::string titre, std::vector<std::string> auteurs,
                 int annee, Cote cote)
    : isbn_{std::move(isbn)},
      titre_{std::move(titre)},
      auteurs_{std::move(auteurs)},
      annee_{annee},
      cote_{std::move(cote)} {
    if (titre_.empty()) {
        throw DonneeInvalide{"Le titre ne peut pas Ãªtre vide"};
    }
    if (auteurs_.empty()) {
        throw DonneeInvalide{"Un ouvrage a au moins un auteur"};
    }
    if (annee_ < 1450 || annee_ > 2100) {
        throw DonneeInvalide{"AnnÃ©e invalide : " + std::to_string(annee_)};
    }
}

}  // namespace uin::bibliotheque
