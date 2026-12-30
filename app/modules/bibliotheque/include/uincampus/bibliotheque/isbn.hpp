#pragma once

#include <compare>
#include <iosfwd>
#include <string>
#include <string_view>

namespace uin::bibliotheque {

// Objet valeur : ISBN-13, stocké sous forme de 13 chiffres sans tirets.
// Invariant : clé de contrôle correcte ; un Isbn existant est toujours valide.
class Isbn {
public:
    // @throws DonneeInvalide si le texte n'est pas un ISBN-13 valide.
    explicit Isbn(std::string_view texte);

    [[nodiscard]] const std::string& valeur() const noexcept { return valeur_; }
    friend auto operator<=>(const Isbn&, const Isbn&) = default;

private:
    std::string valeur_;
};

std::ostream& operator<<(std::ostream& os, const Isbn& isbn);

}  // namespace uin::bibliotheque