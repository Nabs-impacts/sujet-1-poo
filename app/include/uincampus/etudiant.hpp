#pragma once

#include <string>

#include <uincampus/matricule.hpp>
#include <uincampus/personne.hpp>

namespace uin {

// Regroupe les champs nécessaires pour créer un étudiant.
struct Identite {
    Matricule matricule;
    std::string nom;
    std::string prenom;
};

// Étudiant du campus, identifié par son matricule.
class Etudiant : public Personne {
public:
    explicit Etudiant(Identite identite);

    [[nodiscard]] const Matricule& matricule() const { return matricule_; }

private:
    Matricule matricule_;
};

}
