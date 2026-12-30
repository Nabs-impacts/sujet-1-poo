#pragma once

#include <chrono>
#include <cstddef>

#include <uincampus/bibliotheque/erreurs.hpp>

namespace uin::bibliotheque {

enum class TypeUsager { Etudiant, Enseignant };

/// Objet valeur : règle d'emprunt d'un type d'usager.
/// Invariant : au moins 1 ouvrage autorisé, durée d'au moins 1 jour.
class RegleEmprunt {
public:
    /// @throws DonneeInvalide si un paramètre est nul ou négatif.
    RegleEmprunt(std::size_t max_ouvrages, std::chrono::days duree)
        : max_ouvrages_{max_ouvrages}, duree_{duree} {
        if (max_ouvrages_ == 0 || duree_ < std::chrono::days{1}) {
            throw DonneeInvalide{"Règle d'emprunt invalide"};
        }
    }

    [[nodiscard]] std::size_t max_ouvrages() const noexcept { return max_ouvrages_; }
    [[nodiscard]] std::chrono::days duree() const noexcept { return duree_; }

    // Étudiant : 3 ouvrages pour 14 jours, enseignant : 8 ouvrages pour 30 jours.
    [[nodiscard]] static RegleEmprunt etudiant() { return {3, std::chrono::days{14}}; }
    [[nodiscard]] static RegleEmprunt enseignant() { return {8, std::chrono::days{30}}; }
    [[nodiscard]] static RegleEmprunt pour(TypeUsager type) {
        return type == TypeUsager::Etudiant ? etudiant() : enseignant();
    }

private:
    std::size_t max_ouvrages_;
    std::chrono::days duree_;
};

}  // namespace uin::bibliotheque
