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
    void ajouterExemplaire(const Exemplaire& exemplaire);

    /// Emprunte un exemplaire selon les regles du type d'usager (quota, duree).
    /// @throws ErreurBibliotheque si le quota est atteint, si l'exemplaire est
    ///         inconnu ou indisponible.
    void emprunter(const std::string& matricule, TypeUsager type,
                   int numeroExemplaire, Date date);

    /// Enregistre un emprunt deja construit (utilise aussi par le chargement CSV).
    /// @throws ErreurBibliotheque si l'exemplaire est inconnu ou indisponible.
    void ajouterEmprunt(const Emprunt& emprunt);

    /// Rend un exemplaire. Retourne le nombre de jours de suspension (0 si pas de retard).
    /// @throws ErreurBibliotheque si l'exemplaire n'est pas emprunte.
    int rendre(int numeroExemplaire, Date dateRetour);

    // Emprunts dont l'echeance est depassee a la date donnée.
    [[nodiscard]] std::vector<Emprunt> listerRetards(Date aujourdhui) const;

    [[nodiscard]] bool contientOuvrage(const Isbn& isbn) const;

    [[nodiscard]] const std::vector<Ouvrage>& ouvrages() const { return ouvrages_; }
    [[nodiscard]] const std::vector<Exemplaire>& exemplaires() const { return exemplaires_; }
    [[nodiscard]] const std::vector<Emprunt>& emprunts() const { return emprunts_; }

private:
    std::vector<Exemplaire>::iterator trouverExemplaire(int numero);

    std::vector<Ouvrage> ouvrages_;
    std::vector<Exemplaire> exemplaires_;
    std::vector<Emprunt> emprunts_;
};

}  
