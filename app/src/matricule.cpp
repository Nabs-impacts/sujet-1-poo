#include <uincampus/matricule.hpp>

#include <format>
#include <stdexcept>
#include <utility>

#include <uincampus/erreurs.hpp>

namespace uin {

namespace {

int versEntier(std::string_view chiffres) {
    int valeur{0};
    for (char c : chiffres) {
        valeur = valeur * 10 + (c - '0');
    }
    return valeur;
}

constexpr bool estChiffre(char c) {
    return c >= '0' && c <= '9';
}

}

bool Matricule::estValide(std::string_view texte) {
    if (texte.size() != prefixe.size() + 9 || !texte.starts_with(prefixe)) {
        return false;
    }
    // Après le préfixe : "-AAAA-NNN", donc tirets en position 0 et 5.
    const std::string_view suite = texte.substr(prefixe.size());
    if (suite[0] != '-' || suite[5] != '-') {
        return false;
    }
    for (std::size_t i{1}; i < suite.size(); ++i) {
        if (i != 5 && !estChiffre(suite[i])) {
            return false;
        }
    }
    // Le numéro 000 n'est pas attribué.
    return versEntier(suite.substr(6, 3)) >= 1;
}

Matricule::Matricule(std::string texte) : texte_{std::move(texte)} {
    if (!estValide(texte_)) {
        throw std::invalid_argument(std::format(
            "Matricule invalide : « {} » (format attendu : {}-AAAA-NNN)", texte_, prefixe));
    }
}

int Matricule::annee() const {
    return versEntier(std::string_view{texte_}.substr(prefixe.size() + 1, 4));
}

int Matricule::numero() const {
    return versEntier(std::string_view{texte_}.substr(prefixe.size() + 6, 3));
}

Matricule::Generateur::Generateur(int annee, int dernierNumero)
    : annee_{annee}, dernierNumero_{dernierNumero} {
    if (annee_ < 1000 || annee_ > 9999) {
        throw std::invalid_argument(
            std::format("Générateur : année invalide ({})", annee_));
    }
    if (dernierNumero_ < 0 || dernierNumero_ > numeroMax) {
        throw std::invalid_argument(
            std::format("Générateur : dernier numéro invalide ({})", dernierNumero_));
    }
}

Matricule Matricule::Generateur::suivant() {
    // On refuse avant d'incrémenter pour ne pas dépasser 999.
    if (dernierNumero_ >= numeroMax) {
        throw CapaciteAtteinte{
            std::format("Plus aucun numéro de matricule disponible pour {}", annee_)};
    }
    ++dernierNumero_;
    return Matricule{std::format("{}-{:04}-{:03}", prefixe, annee_, dernierNumero_)};
}

}
