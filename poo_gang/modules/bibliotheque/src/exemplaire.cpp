#include <uincampus/bibliotheque/exemplaire.hpp>

#include <string>
#include <utility>

#include <uincampus/bibliotheque/erreurs.hpp>

namespace uin::bibliotheque {

std::string_view nom(EtatExemplaire etat) noexcept {
    switch (etat) {
        case EtatExemplaire::Disponible:   return "disponible";
        case EtatExemplaire::Emprunte:     return "empruntÃ©";
        case EtatExemplaire::Perdu:        return "perdu";
        case EtatExemplaire::EnReparation: return "en rÃ©paration";
    }
    return "inconnu";
}

Exemplaire::Exemplaire(int numero_inventaire, Isbn isbn)
    : numero_{numero_inventaire}, isbn_{std::move(isbn)} {
    if (numero_ <= 0) {
        throw DonneeInvalide{"Le numÃ©ro d'inventaire doit Ãªtre positif"};
    }
}

void Exemplaire::emprunter() {
    if (etat_ != EtatExemplaire::Disponible) {
        throw ExemplaireIndisponible{"Exemplaire " + std::to_string(numero_) +
                                     " non disponible (" + std::string{nom(etat_)} + ")"};
    }
    etat_ = EtatExemplaire::Emprunte;
}

void Exemplaire::rendre() {
    if (etat_ != EtatExemplaire::Emprunte) {
        throw ExemplaireIndisponible{"Exemplaire " + std::to_string(numero_) +
                                     " non empruntÃ© (" + std::string{nom(etat_)} + ")"};
    }
    etat_ = EtatExemplaire::Disponible;
}

void Exemplaire::declarer_perdu() noexcept {
    etat_ = EtatExemplaire::Perdu;
}

}  // namespace uin::bibliotheque
