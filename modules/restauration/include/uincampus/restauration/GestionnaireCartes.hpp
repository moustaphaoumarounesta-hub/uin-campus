#pragma once

#include <string>
#include <vector>

#include "uincampus/restauration/Carte.hpp"

namespace uin::restauration {

class GestionnaireCartes {
public:
    void ajouter_carte(const Carte& carte);
    Carte* trouver_par_id(const std::string& id_carte) noexcept;
    const Carte* trouver_par_id(const std::string& id_carte) const noexcept;
    const std::vector<Carte>& lister_cartes() const noexcept;

private:
    std::vector<Carte> cartes_;
};

}  // namespace uin::restauration
