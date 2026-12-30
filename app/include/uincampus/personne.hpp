#pragma once

#include <string>
#include <string_view>

namespace uin {

struct EtatCivil {
    std::string nom;
    std::string prenom;
};

// Classe de base des membres du campus : nom et prénom obligatoires.
class Personne {
public:
    [[nodiscard]] const std::string& nom() const { return etatCivil_.nom; }
    [[nodiscard]] const std::string& prenom() const { return etatCivil_.prenom; }

    [[nodiscard]] std::string nomComplet() const;

protected:
    explicit Personne(EtatCivil etatCivil);

    ~Personne() = default;
    Personne(const Personne&) = default;
    Personne& operator=(const Personne&) = default;
    Personne(Personne&&) noexcept = default;
    Personne& operator=(Personne&&) noexcept = default;

    static void verifierNonVide(std::string_view valeur, std::string_view description);

private:
    EtatCivil etatCivil_;
};

}
