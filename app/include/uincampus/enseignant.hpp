#pragma once

#include <string>
#include <string_view>

#include <uincampus/personne.hpp>

namespace uin {

enum class Grade { Assistant, MaitreAssistant, MaitreDeConferences, Professeur };

[[nodiscard]] std::string_view libelle(Grade grade);
[[nodiscard]] std::string_view titre(Grade grade);

class Enseignant : public Personne {
public:
    Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite);

    [[nodiscard]] Grade grade() const { return grade_; }
    [[nodiscard]] const std::string& specialite() const { return specialite_; }

    [[nodiscard]] std::string nomComplet() const;

private:
    Grade grade_;
    std::string specialite_;
};

}
