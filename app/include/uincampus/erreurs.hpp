#pragma once

#include <stdexcept>

namespace uin {

class ErreurUIN : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ConflitDonnees final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

class CapaciteAtteinte final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

class SaisieInterrompue final : public ErreurUIN {
public:
    SaisieInterrompue() : ErreurUIN{"Saisie interrompue : fin de l'entrée"} {}
};

class FormatInvalide final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

class ErreurFichier final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

}
