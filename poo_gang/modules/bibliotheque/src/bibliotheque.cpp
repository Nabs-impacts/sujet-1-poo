#include "uincampus/bibliotheque/bibliotheque.hpp"

#include <algorithm>

namespace uin::bibliotheque {

bool Bibliotheque::contientOuvrage(const Isbn& isbn) const {
    return std::any_of(ouvrages_.begin(), ouvrages_.end(),
                       [&](const Ouvrage& o) { return o.isbn() == isbn; });
}

std::vector<Exemplaire>::iterator Bibliotheque::trouverExemplaire(int numero) {
    return std::find_if(exemplaires_.begin(), exemplaires_.end(),
                        [&](const Exemplaire& e) { return e.numero() == numero; });
}

void Bibliotheque::ajouterOuvrage(const Ouvrage& ouvrage) {
    if (contientOuvrage(ouvrage.isbn())) {
        throw ErreurBibliotheque("ouvrage deja present : " + ouvrage.isbn().valeur());
    }
    ouvrages_.push_back(ouvrage);
}

void Bibliotheque::ajouterExemplaire(const Exemplaire& exemplaire) {
    if (!contientOuvrage(exemplaire.isbn())) {
        throw ErreurBibliotheque("ISBN inconnu : " + exemplaire.isbn().valeur());
    }
    if (trouverExemplaire(exemplaire.numero()) != exemplaires_.end()) {
        throw ErreurBibliotheque("numero d'inventaire deja utilise : " +
                                 std::to_string(exemplaire.numero()));
    }
    if (!exemplaire.estDisponible()) {
        throw ErreurBibliotheque("un exemplaire doit etre disponible quand on l'ajoute");
    }
    exemplaires_.push_back(exemplaire);
}

void Bibliotheque::emprunter(const std::string& matricule, TypeUsager type,
                             int numeroExemplaire, Date date) {
    const RegleEmprunt regle = RegleEmprunt::pour(type);

    // Combien d'ouvrages cet usager a-t-il deja en cours ?
    const int nbEnCours = static_cast<int>(
        std::count_if(emprunts_.begin(), emprunts_.end(),
                      [&](const Emprunt& e) { return e.matricule() == matricule; }));

    if (nbEnCours >= regle.quota()) {
        throw ErreurBibliotheque("quota atteint pour " + matricule + " (" +
                                 std::to_string(regle.quota()) + " ouvrages maximum)");
    }

    ajouterEmprunt(Emprunt(matricule, numeroExemplaire, date, regle.dureeJours()));
}

void Bibliotheque::ajouterEmprunt(const Emprunt& emprunt) {
    const auto exemplaire = trouverExemplaire(emprunt.numeroExemplaire());
    if (exemplaire == exemplaires_.end()) {
        throw ErreurBibliotheque("exemplaire inconnu : " +
                                 std::to_string(emprunt.numeroExemplaire()));
    }

    // Lance une exception si l'exemplaire n'est pas disponible : rien n'a change encore.
    exemplaire->emprunter();
    emprunts_.push_back(emprunt);
}

int Bibliotheque::rendre(int numeroExemplaire, Date dateRetour) {
    const auto emprunt = std::find_if(
        emprunts_.begin(), emprunts_.end(),
        [&](const Emprunt& e) { return e.numeroExemplaire() == numeroExemplaire; });

  
