#include <uincampus/bibliotheque/isbn.hpp>

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ostream>

#include <uincampus/bibliotheque/erreurs.hpp>

namespace uin::bibliotheque {
namespace {

// Retire les tirets et les espaces pour ne garder que les chiffres.
std::string normaliser(std::string_view texte) {
    std::string resultat;
    std::ranges::copy_if(texte, std::back_inserter(resultat),
                         [](char c) { return c != '-' && c != ' '; });
    return resultat;
}

bool est_isbn13_valide(const std::string& s) {
    constexpr std::size_t longueur = 13;
    if (s.size() != longueur) {
        return false;
    }
    if (!std::ranges::all_of(s, [](char c) { return c >= '0' && c <= '9'; })) {
        return false;
    }
    // Clé ISBN-13 : somme des chiffres pondérés 1,3,1,3... divisible par 10.
    int somme = 0;
    for (std::size_t i = 0; i < longueur; ++i) {
        const int chiffre = s[i] - '0';
        somme += chiffre * (i % 2 == 0 ? 1 : 3);
    }
    return somme % 10 == 0;
}

}  // namespace

Isbn::Isbn(std::string_view texte) : valeur_{normaliser(texte)} {
    if (!est_isbn13_valide(valeur_)) {
        throw DonneeInvalide{"ISBN-13 invalide : " + std::string{texte}};
    }
}

std::ostream& operator<<(std::ostream& os, const Isbn& isbn) {
    return os << isbn.valeur();
}

}  