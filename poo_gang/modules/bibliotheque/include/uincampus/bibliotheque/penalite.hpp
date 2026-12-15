#pragma once

#include <chrono>

#include <uincampus/bibliotheque/emprunt.hpp>

namespace uin::bibliotheque {

/// Jours de suspension dus pour un emprunt rendu à `date_retour`.
/// Règle retenue (à  valider avec l'équipe) : 1 jour de suspension par jour
/// de retard ; rendu le jour de l'échéance -> 0 ; le lendemain -> 1.
[[nodiscard]] inline std::chrono::days jours_de_suspension(const Emprunt& emprunt,
                                                           Emprunt::Jour date_retour) noexcept {
    return emprunt.jours_de_retard(date_retour);
}

}  // namespace uin::bibliotheque
