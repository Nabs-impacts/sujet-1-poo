#include <uincampus/etudiant.hpp>

#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : Personne{EtatCivil{.nom = std::move(identite.nom),
                         .prenom = std::move(identite.prenom)}},
      matricule_{std::move(identite.matricule)} {}

}
