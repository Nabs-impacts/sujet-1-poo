#include <uincampus/enseignant.hpp>

#include <format>
#include <utility>

namespace uin {

std::string_view libelle(Grade grade) {
    switch (grade) {
        case Grade::Assistant:           return "Assistant";
        case Grade::MaitreAssistant:     return "Maître-assistant";
        case Grade::MaitreDeConferences: return "Maître de conférences";
        case Grade::Professeur:          return "Professeur titulaire";
    }
    return "Inconnu";
}

std::string_view titre(Grade grade) {
    switch (grade) {
        case Grade::Assistant:           return "";
        case Grade::MaitreAssistant:     return "Dr";
        case Grade::MaitreDeConferences: return "Dr";
        case Grade::Professeur:          return "Pr";
    }
    return "";
}

Enseignant::Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite)
    : Personne{std::move(etatCivil)}, grade_{grade}, specialite_{std::move(specialite)} {
    verifierNonVide(specialite_, "La spécialité");
}

std::string Enseignant::nomComplet() const {
    const std::string_view t = titre(grade_);
    // Les assistants n'ont pas de titre à afficher.
    if (t.empty()) {
        return Personne::nomComplet();
    }
    return std::format("{} {}", t, Personne::nomComplet());
}

}
