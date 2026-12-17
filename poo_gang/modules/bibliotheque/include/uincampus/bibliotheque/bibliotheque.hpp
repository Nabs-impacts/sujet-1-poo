#pragma once

#include <string>
#include <vector>

#include <uincampus/bibliotheque/emprunt.hpp>
#include <uincampus/bibliotheque/erreurs.hpp>
#include <uincampus/bibliotheque/exemplaire.hpp>
#include <uincampus/bibliotheque/ouvrage.hpp>
#include <uincampus/bibliotheque/regle_emprunt.hpp>

namespace uin::bibliotheque {

/// Service principal : il garde le catalogue, les exemplaires et les emprunts en cours.
///
/// Invariants :
///  - deux ouvrages n'ont jamais le meme ISBN ;
///  - deux exemplaires n'ont jamais le meme numero d'inventaire ;
///  - chaque exemplaire appartient a un ouvrage du catalogue ;
///  - un exemplaire emprunte correspond a exactement un emprunt en cours.
///
/// Garantie : si une operation echoue (exception), la bibliotheque reste inchangee.
class Bibliotheque {
public:
    using Jour = Emprunt::Jour;

    /// @throws DonneeInvalide si l'ISBN existe deja.
    void ajouter_ouvrage(const Ouvrage& ouvrage);

    /// @throws ElementInconnu si l'ISBN n'est pas dans le catalogue.
    /// @throws DonneeInvalide si le numero d'inventaire existe deja.
    /// @throws ExemplaireIndisponible si l'exemplaire n'est pas disponible.
    void ajouter_exemplaire(const Exemplaire& exemplaire);

    /// Emprunte un exemplaire selon la regle du type d'usager (quota, duree).
    /// @throws QuotaDepasse si l'usager a deja atteint son quota.
    /// @throws ElementInconnu si l'exemplaire n'existe pas.
    /// @throws ExemplaireIndisponible si l'exemplaire n'est pas disponible.
    void emprunter(const std::string& id_usager, TypeUsager type, int numero_inventaire,
                   Jour jour);

    /// Enregistre un emprunt deja construit (utilise aussi par le chargement CSV).
    /// @throws ElementInconnu si l'exemplaire n'existe pas.
    /// @throws ExemplaireIndisponible si l'exemplaire n'est pas disponible.
    void ajouter_emprunt(const Emprunt& emprunt);

    /// Rend un exemplaire. Retourne le nombre de jours de suspension
    /// (1 jour par jour de retard, 0 si rendu a temps).
    /// @throws ElementInconnu si aucun emprunt en cours ne concerne cet exemplaire.
    int rendre(int numero_inventaire, Jour jour_retour);

    /// Emprunts dont l'echeance est depassee au jour donne.
    [[nodiscard]] std::vector<Emprunt> lister_retards(Jour jour) const;

    [[nodiscard]] bool contient_ouvrage(const Isbn& isbn) const;

    [[nodiscard]] const std::vector<Ouvrage>& ouvrages() const noexcept { return ouvrages_; }
    [[nodiscard]] const std::vector<Exemplaire>& exemplaires() const noexcept { return exemplaires_; }
    [[nodiscard]] const std::vector<Emprunt>& emprunts() const noexcept { return emprunts_; }

private:
    std::vector<Exemplaire>::iterator trouver_exemplaire(int numero_inventaire);

    std::vector<Ouvrage> ouvrages_;
    std::vector<Exemplaire> exemplaires_;
    std::vector<Emprunt> emprunts_;
};

}  // namespace uin::bibliotheque
