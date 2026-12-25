#pragma once

#include <string>
#include <vector>

#include <uincampus/bibliotheque/cote.hpp>
#include <uincampus/bibliotheque/isbn.hpp>

namespace uin::bibliotheque {

/// Entité : un titre du catalogue (indépendant du nombre d'exemplaires).
/// Invariants : titre non vide, au moins un auteur, année entre 1450 et 2100.
/// L'ISBN identifie l'ouvrage.
class Ouvrage {
public:
    /// @throws DonneeInvalide si un invariant n'est pas respectÃ©.
    Ouvrage(Isbn isbn, std::string titre, std::vector<std::string> auteurs,
            int annee, Cote cote);

    [[nodiscard]] const Isbn& isbn() const noexcept { return isbn_; }
    [[nodiscard]] const std::string& titre() const noexcept { return titre_; }
    [[nodiscard]] const std::vector<std::string>& auteurs() const noexcept { return auteurs_; }
    [[nodiscard]] int annee() const noexcept { return annee_; }
    [[nodiscard]] const Cote& cote() const noexcept { return cote_; }

private:
    Isbn isbn_;
    std::string titre_;
    std::vector<std::string> auteurs_;
    int annee_;
    Cote cote_;
};

}  // namespace uin::bibliotheque
