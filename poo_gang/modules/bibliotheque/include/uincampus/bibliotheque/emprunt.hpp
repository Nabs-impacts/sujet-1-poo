#pragma once

#include <chrono>
#include <string>
#include <utility>

#include <uincampus/bibliotheque/erreurs.hpp>

namespace uin::bibliotheque {

/// Objet valeur : un emprunt en cours (lien par identifiants, sans pointeur).
/// Invariants : numéro d'inventaire > 0, identifiant d'usager non vide,
/// durée >= 1 jour. L'échéance = date d'emprunt + durée.
class Emprunt {
public:
    using Jour = std::chrono::sys_days;

    /// @throws DonneeInvalide si un invariant n'est pas respecté.
    Emprunt(int numero_inventaire, std::string id_usager, Jour date_emprunt,
            std::chrono::days duree)
        : numero_{numero_inventaire},
          id_usager_{std::move(id_usager)},
          date_emprunt_{date_emprunt},
          echeance_{date_emprunt + duree} {
        if (numero_ <= 0 || id_usager_.empty() || duree < std::chrono::days{1}) {
            throw DonneeInvalide{"Emprunt invalide"};
        }
    }

    [[nodiscard]] int numero_inventaire() const noexcept { return numero_; }
    [[nodiscard]] const std::string& id_usager() const noexcept { return id_usager_; }
    [[nodiscard]] Jour date_emprunt() const noexcept { return date_emprunt_; }
    [[nodiscard]] Jour echeance() const noexcept { return echeance_; }

    /// En retard strictement après l'échéance (rendu le jour d'échéance : à temps).
    [[nodiscard]] bool en_retard(Jour jour) const noexcept { return jour > echeance_; }

    [[nodiscard]] std::chrono::days jours_de_retard(Jour jour) const noexcept {
        return jour > echeance_ ? jour - echeance_ : std::chrono::days{0};
    }

private:
    int numero_;
    std::string id_usager_;
    Jour date_emprunt_;
    Jour echeance_;
};

}  // namespace uin::bibliotheque
