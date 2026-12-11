#pragma once

#include <chrono>
#include <string>
#include <vector>

#include "uincampus/bibliotheque/emprunt.hpp"
#include "uincampus/bibliotheque/erreurs.hpp"
#include "uincampus/bibliotheque/exemplaire.hpp"
#include "uincampus/bibliotheque/ouvrage.hpp"
#include "uincampus/bibliotheque/regle_emprunt.hpp"

namespace uin::bibliotheque {

using Date = std::chrono::year_month_day;

/// Service principal : il garde le catalogue, les exemplaires et les emprunts en cours.
///
/// Invariants :
///  - deux ouvrages n'ont jamais le meme ISBN ;
///  - deux exemplaires n'ont jamais le meme numero d'inventaire ;
///  - chaque exemplaire appartient a un ouvrage du catalogue ;
///  - un exemplaire emprunte a exactement un emprunt en cours, et inversement.
///
/// Garantie : si une operation echoue (exception), la bibliotheque reste inchangee.
class Bibliotheque {
public:
    /// @throws ErreurBibliotheque si l'ISBN existe deja.
    void ajouterOuvrage(const Ouvrage& ouvrage);

    /// @throws ErreurBibliotheque si l'ISBN est inconnu, si le numero existe deja,
    ///         ou si l'exemplaire n'est pas disponible.
    void ajouterExe
