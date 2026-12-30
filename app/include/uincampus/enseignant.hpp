#pragma once

#include <string>
#include <string_view>

#include <uincampus/personne.hpp>

namespace uin {

enum class Grade { Assistant, MaitreAssistant, MaitreDeConferences, Professeur };

// libelle() donne le nom lisible du grade, titre() son préfixe (Dr, Pr).
[[nodiscard]] std::string_view libelle(Grade grade);
[[nodiscard]] std::string_view titre(Grade grade);

// Enseignant du campus, avec son grade et sa spécialité.
class Enseignant : public Personne {
public:
    Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite);

    [[nodiscard]] Grade grade() const { return grade_; }
    [[nodiscard]] const std::string& specialite() const { return specialite_; }

    // Ajoute le titre du grade devant le nom, sauf pour les assistants.
    [[nodiscard]] std::string nomComplet() const;

private:
    Grade grade_;
    std::string specialite_;
};

}
