#include "uincampus/restauration/Carte.hpp"
#include "uincampus/restauration/Montant.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    using uin::restauration::Carte;
    using uin::restauration::EtatCarte;
    using uin::restauration::Montant;
    using uin::restauration::ProfilUsager;

    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--aide" || arg == "-h") {
            std::cout << "Usage: uin-restauration [--aide] [--version]\n";
            return 0;
        }
        if (arg == "--version" || arg == "-v") {
            std::cout << "uin-restauration 0.1.0\n";
            return 0;
        }
        std::cerr << "Option inconnue: " << arg << "\n";
        return 1;
    }

    Carte carte{"CARTE-001", "MAT-2026-01", ProfilUsager::Etudiant};

    std::cout << "=== UIN-Campus : Module Restauration ===\n";
    std::cout << "Carte: " << carte.id_carte() << " (" << carte.matricule() << ")\n";

    carte.recharger(Montant{5000});
    std::cout << "Apres recharge 5000 FCFA -> solde: " << carte.solde() << "\n";

    Montant repas = Carte::tarif_par_defaut(carte.profil());
    carte.payer_repas(repas);
    std::cout << "Apres 1 repas (" << repas << ") -> solde: " << carte.solde()
              << ", depense jour: " << carte.depense_jour() << "\n";

    carte.bloquer();
    try {
        carte.payer_repas(repas);
    } catch (const std::exception& e) {
        std::cout << "Blocage OK: " << e.what() << "\n";
    }

    carte.debloquer();
    std::cout << "Historique (" << carte.historique().size() << " operations):\n";
    for (const auto& op : carte.historique()) {
        std::cout << "  - " << op.type << " | " << op.montant
                  << " | solde apres: " << op.solde_apres << "\n";
    }

    return 0;
}
