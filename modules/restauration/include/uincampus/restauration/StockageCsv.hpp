#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "uincampus/restauration/Carte.hpp"

namespace uin::restauration {

// Format CSV attendu (séparateur ';') :
// id_carte;matricule;profil;etat;solde;depense_jour
void sauvegarder_cartes(const std::filesystem::path& chemin,
                        const std::vector<Carte>& cartes);

std::vector<Carte> charger_cartes(const std::filesystem::path& chemin);

}  // namespace uin::restauration
