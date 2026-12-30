#include "uincampus/restauration/GestionnaireCartes.hpp"

#include <stdexcept>

namespace uin::restauration {

void GestionnaireCartes::ajouter_carte(const Carte& carte) {
    if (trouver_par_id(carte.id_carte()) != nullptr) {
        throw std::invalid_argument("Carte deja existante avec l'id : " + carte.id_carte());
    }
    cartes_.push_back(carte);
}

Carte* GestionnaireCartes::trouver_par_id(const std::string& id_carte) noexcept {
    for (Carte& carte : cartes_) {
        if (carte.id_carte() == id_carte) {
            return &carte;
        }
    }
    return nullptr;
}

const Carte* GestionnaireCartes::trouver_par_id(const std::string& id_carte) const noexcept {
    for (const Carte& carte : cartes_) {
        if (carte.id_carte() == id_carte) {
            return &carte;
        }
    }
    return nullptr;
}

const std::vector<Carte>& GestionnaireCartes::lister_cartes() const noexcept {
    return cartes_;
}

}  // namespace uin::restauration
