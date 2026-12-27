#include "uincampus/restauration/Carte.hpp"
#include "uincampus/restauration/Montant.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>

int main() {
    using uin::restauration::Carte;
    using uin::restauration::EtatCarte;
    using uin::restauration::Montant;
    using uin::restauration::ProfilUsager;

    // Test Montant
    Montant a{1000};
    Montant b{500};
    assert((a + b).valeur() == 1500);
    assert((a - b).valeur() == 500);
    assert(a > b);
    assert(a.format_fcfa() == "1000 FCFA");

    // Test Carte : recharge, paiement, plafonds, blocage
    Carte carte{"C-TEST", "MAT-01", ProfilUsager::Etudiant, Montant{10000}, Montant{1200}};
    assert(carte.etat() == EtatCarte::Active);
    assert(carte.solde().valeur() == 0);

    carte.recharger(Montant{2000});
    assert(carte.solde().valeur() == 2000);

    carte.payer_repas(Carte::tarif_par_defaut(carte.profil()));
    assert(carte.solde().valeur() == 1500);
    assert(carte.depense_jour().valeur() == 500);

    carte.bloquer();
    assert(carte.etat() == EtatCarte::Bloquee);
    bool leve_blocage = false;
    try {
        carte.payer_repas(Montant{500});
    } catch (const std::runtime_error&) {
        leve_blocage = true;
    }
    assert(leve_blocage);

    carte.debloquer();
    carte.payer_repas(Montant{700});
    assert(carte.depense_jour().valeur() == 1200);

    bool leve_plafond_jour = false;
    try {
        carte.payer_repas(Montant{100});
    } catch (const std::runtime_error&) {
        leve_plafond_jour = true;
    }
    assert(leve_plafond_jour);

    carte.reinitialiser_jour();
    assert(carte.depense_jour().valeur() == 0);
    assert(carte.historique().size() == 3);

    std::cout << "Tous les tests unitaires ont reussi.\n";
    return 0;
}
