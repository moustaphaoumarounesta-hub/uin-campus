#include "uincampus/restauration/Montant.hpp"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    using uin::restauration::Montant;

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

    Montant tarif_etudiant{500};
    std::cout << "=== UIN-Campus : Module Restauration ===\n";
    std::cout << "Tarif repas etudiant: " << tarif_etudiant << "\n";
    return 0;
}
