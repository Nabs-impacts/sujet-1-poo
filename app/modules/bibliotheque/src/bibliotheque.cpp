#include <uincampus/bibliotheque/bibliotheque.hpp>

#include <algorithm>
#include <iterator>

namespace uin::bibliotheque {

bool Bibliotheque::contient_ouvrage(const Isbn& isbn) const {
    return std::any_of(ouvrages_.begin(), ouvrages_.end(),
                       [&](const Ouvrage& o) { return o.isbn() == isbn; });
}

// Retourne end() si aucun exemplaire ne porte ce numéro.
std::vector<Exemplaire>::iterator Bibliotheque::trouver_exemplaire(int numero_inventaire) {
    return std::find_if(exemplaires_.begin(), exemplaires_.end(),
                        [&](const Exemplaire& e) { return e.numero() == numero_inventaire; });
}

void Bibliotheque::ajouter_ouvrage(const Ouvrage& ouvrage) {
    if (contient_ouvrage(ouvrage.isbn())) {
        throw DonneeInvalide{"ouvrage deja present : " + ouvrage.isbn().valeur()};
    }
    ouvrages_.push_back(ouvrage);
}

void Bibliotheque::ajouter_exemplaire(const Exemplaire& exemplaire) {
    if (!contient_ouvrage(exemplaire.isbn())) {
        throw ElementInconnu{"ISBN inconnu : " + exemplaire.isbn().valeur()};
    }
    if (trouver_exemplaire(exemplaire.numero()) != exemplaires_.end()) {
        throw DonneeInvalide{"numero d'inventaire deja utilise : " +
                             std::to_string(exemplaire.numero())};
    }
    if (!exemplaire.disponible()) {
        throw ExemplaireIndisponible{"un exemplaire doit etre disponible quand on l'ajoute"};
    }
    exemplaires_.push_back(exemplaire);
}

void Bibliotheque::emprunter(const std::string& id_usager, TypeUsager type,
                             int numero_inventaire, Jour jour) {
    const RegleEmprunt regle = RegleEmprunt::pour(type);

    // Combien d'ouvrages cet usager a-t-il deja en cours ?
    const auto nb_en_cours = static_cast<std::size_t>(
        std::count_if(emprunts_.begin(), emprunts_.end(),
                      [&](const Emprunt& e) { return e.id_usager() == id_usager; }));

    if (nb_en_cours >= regle.max_ouvrages()) {
        throw QuotaDepasse{"quota atteint pour " + id_usager + " (" +
                           std::to_string(regle.max_ouvrages()) + " ouvrages maximum)"};
    }

    ajouter_emprunt(Emprunt{numero_inventaire, id_usager, jour, regle.duree()});
}

void Bibliotheque::ajouter_emprunt(const Emprunt& emprunt) {
    const auto exemplaire = trouver_exemplaire(emprunt.numero_inventaire());
    if (exemplaire == exemplaires_.end()) {
        throw ElementInconnu{"exemplaire inconnu : " +
                             std::to_string(emprunt.numero_inventaire())};
    }

    // Lance ExemplaireIndisponible si besoin : rien n'a encore change.
    exemplaire->emprunter();
    try {
        emprunts_.push_back(emprunt);
    } catch (...) {
        // Annule l'état si l'ajout échoue, par exemple par manque de mémoire.
        exemplaire->rendre();
        throw;
    }
}

int Bibliotheque::rendre(int numero_inventaire, Jour jour_retour) {
    const auto emprunt = std::find_if(
        emprunts_.begin(), emprunts_.end(),
        [&](const Emprunt& e) { return e.numero_inventaire() == numero_inventaire; });

    if (emprunt == emprunts_.end()) {
        throw ElementInconnu{"aucun emprunt en cours pour l'exemplaire " +
                             std::to_string(numero_inventaire)};
    }

    // Règle simple : 1 jour de retard = 1 jour de suspension.
    const int jours_suspension =
        static_cast<int>(emprunt->jours_de_retard(jour_retour).count());

    trouver_exemplaire(numero_inventaire)->rendre();
    emprunts_.erase(emprunt);
    return jours_suspension;
}

std::vector<Emprunt> Bibliotheque::lister_retards(Jour jour) const {
    // On copie les emprunts en retard sans toucher à la liste d'origine.
    std::vector<Emprunt> retards;
    std::copy_if(emprunts_.begin(), emprunts_.end(), std::back_inserter(retards),
                 [&](const Emprunt& e) { return e.en_retard(jour); });
    return retards;
}

}  