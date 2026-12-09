#pragma once
#include <compare>
#include <iosfwd>
#include <string>
#include <string_view>
namespace uin::bibliotheque {
/// Objet valeur : ISBN-13.

/// Invariant : 13 chiffres avec clé de contrôle correcte (tirets et espaces

/// du texte d'entrée sont ignorés). Un Isbn existant est toujours valide.
class Isbn {
public:
 /// @throws DonneeInvalide si le texte n'est pas un ISBN-13 valide.   
 explicit Isbn(std::string_view texte);    [[nodiscard]] const std::string& valeur() const noexcept { return valeur_; }
    friend auto operator<=>(const Isbn&, const Isbn&) = default;
private:    
 std::string valeur_;};
std::ostream&
 operator<<(std::ostream& os, const Isbn& isbn);
}  // namespace uin::bibliotheque