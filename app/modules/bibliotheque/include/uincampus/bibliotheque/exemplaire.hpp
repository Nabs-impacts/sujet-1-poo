#pragma once

#include <string_view>

#include <uincampus/bibliotheque/isbn.hpp>

namespace uin::bibliotheque {

enum class EtatExemplaire { Disponible, Emprunte, Perdu, EnReparation };

[[nodiscard]] std::string_view nom(EtatExemplaire etat) noexcept;

/// Entité : un exemplaire physique d'un ouvrage (lien par ISBN, pas par pointeur).
/// Invariant : numéro d'inventaire > 0 ; seules les transitions autorisées
/// de l'état sont possibles.
class Exemplaire {
public:
    /// @throws DonneeInvalide si numero_inventaire <= 0.
    Exemplaire(int numero_inventaire, Isbn isbn);

    [[nodiscard]] int numero() const noexcept { return numero_; }
    [[nodiscard]] const Isbn& isbn() const noexcept { return isbn_; }
    [[nodiscard]] EtatExemplaire etat() const noexcept { return etat_; }
    [[nodiscard]] bool disponible() const noexcept { return etat_ == EtatExemplaire::Disponible; }

    /// Disponible -> Emprunte. Garantie forte.
    /// @throws Exemplaire Indisponible si l'exemplaire n'est pas disponible.
    void emprunter();

    /// Emprunte -> Disponible. Garantie forte.
    /// @throws ExemplaireIndisponible si l'exemplaire n'est pas emprunté.
    void rendre();

    /// Tout état sauf Perdu -> Perdu.
    void declarer_perdu() noexcept;

private:
    int numero_;
    Isbn isbn_;
    EtatExemplaire etat_{EtatExemplaire::Disponible};
};

}  // namespace uin::bibliotheque
