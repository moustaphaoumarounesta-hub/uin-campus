#include "uincampus/restauration/Carte.hpp"
#include "uincampus/restauration/Montant.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

void vider_entree() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

const char* nom_etat(uin::restauration::EtatCarte etat) {
    return etat == uin::restauration::EtatCarte::Active ? "ACTIVE" : "BLOQUEE";
}

const char* nom_profil(uin::restauration::ProfilUsager profil) {
    switch (profil) {
        case uin::restauration::ProfilUsager::Etudiant:
            return "Etudiant";
        case uin::restauration::ProfilUsager::Personnel:
            return "Personnel";
        case uin::restauration::ProfilUsager::Invite:
            return "Invite";
    }
    return "Inconnu";
}

}  // namespace

int main(int argc, char* argv[]) {
    using uin::restauration::Carte;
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

    int choix = -1;
    while (true) {
        std::cout << "\n=== UIN-Campus : Carte Restauration ===\n"
                  << "Carte: " << carte.id_carte() << " | Matricule: " << carte.matricule()
                  << " | Profil: " << nom_profil(carte.profil()) << "\n"
                  << "Etat: " << nom_etat(carte.etat())
                  << " | Solde: " << carte.solde()
                  << " | Depense jour: " << carte.depense_jour() << "\n"
                  << "1. Recharger\n"
                  << "2. Payer un repas (tarif par defaut: " << Carte::tarif_par_defaut(carte.profil()) << ")\n"
                  << "3. Payer un montant personnalise\n"
                  << "4. Bloquer la carte\n"
                  << "5. Debloquer la carte\n"
                  << "6. Afficher l'historique\n"
                  << "7. Reinitialiser le compteur journalier\n"
                  << "0. Quitter\n"
                  << "Choix : ";

        if (!(std::cin >> choix)) {
            vider_entree();
            std::cout << "Entree invalide.\n";
            continue;
        }

        if (choix == 0) {
            break;
        }

        try {
            if (choix == 1) {
                long long val = 0;
                std::cout << "Montant a recharger (FCFA) : ";
                if (!(std::cin >> val)) {
                    vider_entree();
                    std::cout << "Montant invalide.\n";
                    continue;
                }
                carte.recharger(Montant{val});
                std::cout << "Recharge effectuee. Nouveau solde: " << carte.solde() << "\n";
            } else if (choix == 2) {
                Montant tarif = Carte::tarif_par_defaut(carte.profil());
                carte.payer_repas(tarif);
                std::cout << "Repas paye (" << tarif << "). Solde: " << carte.solde() << "\n";
            } else if (choix == 3) {
                long long val = 0;
                std::cout << "Montant du repas (FCFA) : ";
                if (!(std::cin >> val)) {
                    vider_entree();
                    std::cout << "Montant invalide.\n";
                    continue;
                }
                carte.payer_repas(Montant{val});
                std::cout << "Repas paye. Solde: " << carte.solde() << "\n";
            } else if (choix == 4) {
                carte.bloquer();
                std::cout << "Carte bloquee.\n";
            } else if (choix == 5) {
                carte.debloquer();
                std::cout << "Carte debloquee.\n";
            } else if (choix == 6) {
                const auto& hist = carte.historique();
                std::cout << "Historique (" << hist.size() << " operation(s)):\n";
                for (const auto& op : hist) {
                    std::cout << "  - " << op.type << " | " << op.montant
                              << " | solde apres: " << op.solde_apres << "\n";
                }
            } else if (choix == 7) {
                carte.reinitialiser_jour();
                std::cout << "Compteur journalier reinitialise.\n";
            } else {
                std::cout << "Choix inconnu.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Erreur : " << e.what() << "\n";
        }
    }

    return 0;
}
