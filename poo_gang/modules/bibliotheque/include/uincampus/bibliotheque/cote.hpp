#pragma once

#include <compare>
#include <ostream>
#include <string>
#include <utility>

#include <uincampus/bibliotheque/erreurs.hpp>

namespace uin::bibliotheque {

/// Objet valeur : cote de rangement d'un ouvrage (ex. Â« 005.133 STR Â»).
/// Invariant : texte non vide.
class Cote {
public:
    /// @throws DonneeInvalide si la cote est vide.
    explicit Cote(std::string valeur) : valeur_{std::move(valeur)} {
        if (valeur_.empty()) {
            throw DonneeInvalide{"La cote ne peut pas être vide"};
        }
    }

    [[nodiscard]] const std::string& valeur() const noexcept { return valeur_; }

    friend auto operator<=>(const Cote&, const Cote&) = default;

private:
    std::string valeur_;
};

inline std::ostream& operator<<(std::ostream& os, const Cote& cote) {
    return os << cote.valeur();
}

}  // namespace uin::bibliotheque
