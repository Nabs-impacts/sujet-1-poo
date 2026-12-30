#pragma once

#include <stdexcept>

namespace uin {

// Erreur de base du socle, pour distinguer nos erreurs des erreurs système.
class ErreurUIN : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Données en conflit, par exemple un doublon.
class ConflitDonnees final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

// Limite atteinte, par exemple le dernier numéro de matricule.
class CapaciteAtteinte final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

// Fin de l'entrée standard (Ctrl-D ou flux terminé).
class SaisieInterrompue final : public ErreurUIN {
public:
    SaisieInterrompue() : ErreurUIN{"Saisie interrompue : fin de l'entrée"} {}
};

// Contenu de fichier ou de saisie mal formé.
class FormatInvalide final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

// Fichier impossible à ouvrir ou à écrire.
class ErreurFichier final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

}
