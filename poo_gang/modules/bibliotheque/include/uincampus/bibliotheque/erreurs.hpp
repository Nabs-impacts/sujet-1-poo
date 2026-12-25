#pragma once

#include <uincampus/erreurs.hpp>  // uin::ErreurUIN -- AJUSTER selon le socle

namespace uin::bibliotheque {

/// Erreur métier de base du module bibliothèque.
class ErreurBibliotheque : public uin::ErreurUIN {
public:
    using uin::ErreurUIN::ErreurUIN;
};

/// DonnÃée invalide (ISBN, cote, titre, valeur hors limites...).
class DonneeInvalide : public ErreurBibliotheque {
public:
    using ErreurBibliotheque::ErreurBibliotheque;
};

/// Quota d'emprunts de l'usager atteint.
class QuotaDepasse : public ErreurBibliotheque {
public:
    using ErreurBibliotheque::ErreurBibliotheque;
};

/// Opération impossible sur l'état courant de l'exemplaire.
class ExemplaireIndisponible : public ErreurBibliotheque {
public:
    using ErreurBibliotheque::ErreurBibliotheque;
};

/// Emprunt, exemplaire ou ouvrage introuvable.
class ElementInconnu : public ErreurBibliotheque {
public:
    using ErreurBibliotheque::ErreurBibliotheque;
};

}  // namespace uin::bibliotheque
