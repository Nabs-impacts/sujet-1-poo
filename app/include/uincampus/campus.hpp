#pragma once

#include <string>
#include <vector>

#include <uincampus/enseignant.hpp>
#include <uincampus/etudiant.hpp>

namespace uin {

// Vue simplifiée d'un usager, utilisée pour les recherches et l'affichage.
struct UsagerCampus {
    std::string identifiant;
    std::string nom_complet;
    bool est_enseignant = false;
};

// Données du campus, avec une liste d'usagers qui sert d'index par identifiant.
struct Campus {
    std::vector<Etudiant> etudiants;
    std::vector<Enseignant> enseignants;
    std::vector<UsagerCampus> usagers;
};

[[nodiscard]] bool est_usager_connu(const Campus& campus, const std::string& identifiant);
[[nodiscard]] bool est_enseignant(const Campus& campus, const std::string& identifiant);
[[nodiscard]] std::string nom_usager(const Campus& campus, const std::string& identifiant);
[[nodiscard]] Campus charger_campus_csv(const std::string& chemin);

}
