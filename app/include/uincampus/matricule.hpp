#pragma once

#include <string>
#include <string_view>

namespace uin {

// Matricule étudiant au format UIN-AAAA-NNN (numéro entre 001 et 999).
class Matricule {
public:
    class Generateur;

    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    explicit Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);

    [[nodiscard]] const std::string& texte() const { return texte_; }
    [[nodiscard]] int annee() const;
    [[nodiscard]] int numero() const;

private:
    std::string texte_;
};

// Génère les matricules d'une année sans jamais réutiliser un numéro.
class Matricule::Generateur {
public:
    explicit Generateur(int annee, int dernierNumero = 0);

    [[nodiscard]] Matricule suivant();

    [[nodiscard]] int annee() const { return annee_; }
    [[nodiscard]] int dernierNumero() const { return dernierNumero_; }

private:
    int annee_;
    int dernierNumero_;
};

}
