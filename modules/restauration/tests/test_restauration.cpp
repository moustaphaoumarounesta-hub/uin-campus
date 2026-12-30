#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "uincampus/restauration/Carte.hpp"
#include "uincampus/restauration/GestionnaireCartes.hpp"
#include "uincampus/restauration/Montant.hpp"
#include "uincampus/restauration/StockageCsv.hpp"

namespace {

int g_ok = 0;
int g_ko = 0;

void verifier(bool condition, const std::string& nom) {
    if (condition) {
        ++g_ok;
        std::cout << "[OK] " << nom << "\n";
    } else {
        ++g_ko;
        std::cerr << "[KO] " << nom << "\n";
    }
}

template <typename Fn>
void verifier_exception(Fn&& fn, const std::string& nom) {
    try {
        fn();
        ++g_ko;
        std::cerr << "[KO] " << nom << " (aucune exception levee)\n";
    } catch (const std::exception&) {
        ++g_ok;
        std::cout << "[OK] " << nom << "\n";
    }
}

}  // namespace

int main() {
    using uin::restauration::Carte;
    using uin::restauration::EtatCarte;
    using uin::restauration::GestionnaireCartes;
    using uin::restauration::Montant;
    using uin::restauration::ProfilUsager;
    using uin::restauration::charger_cartes;
    using uin::restauration::sauvegarder_cartes;

    // 1. Montant : calculs et format FCFA
    const Montant m1{5000};
    const Montant m2{500};
    const Montant somme = m1 + m2;
    verifier(somme.valeur() == 5500, "Montant addition +");
    verifier((m1 - m2).valeur() == 4500, "Montant soustraction -");
    verifier(m1.format_fcfa().find("5000") != std::string::npos, "Montant format_fcfa contient 5000");

    // 2. Carte : recharge valide/négative, paiement, solde insuffisant, plafond, blocage
    Carte carte("CARTE-T1", "MAT-001", ProfilUsager::Etudiant);
    carte.recharger(Montant{5000});
    verifier(carte.solde().valeur() == 5000, "Recharge valide 5000");

    verifier_exception([&]() { carte.recharger(Montant{-100}); }, "Recharge negative refusee");

    carte.payer_repas(Montant{500});
    verifier(carte.solde().valeur() == 4500, "Paiement repas 500");
    verifier(carte.depense_jour().valeur() == 500, "Depense journaliere mise a jour");

    verifier_exception([&]() { carte.payer_repas(Montant{999999}); }, "Solde insuffisant refuse");

    Carte carte_plafond("CARTE-T2", "MAT-002", ProfilUsager::Etudiant,
                        Montant{100000}, Montant{1000});
    carte_plafond.recharger(Montant{5000});
    carte_plafond.payer_repas(Montant{1000});
    verifier_exception([&]() { carte_plafond.payer_repas(Montant{100}); },
                       "Plafond journalier depasse refuse");

    carte.bloquer();
    verifier(carte.etat() == EtatCarte::Bloquee, "Blocage carte");
    verifier_exception([&]() { carte.payer_repas(Montant{500}); }, "Paiement refuse si bloquee");
    carte.debloquer();
    verifier(carte.etat() == EtatCarte::Active, "Deblocage carte");

    // 3. GestionnaireCartes : ajout, doublon, recherche, listing
    GestionnaireCartes gestionnaire;
    gestionnaire.ajouter_carte(carte);
    gestionnaire.ajouter_carte(carte_plafond);
    verifier(gestionnaire.lister_cartes().size() == 2, "Gestionnaire liste 2 cartes");
    verifier(gestionnaire.trouver_par_id("CARTE-T1") != nullptr, "Recherche carte existante");
    verifier(gestionnaire.trouver_par_id("INEXISTANTE") == nullptr, "Recherche carte absente");
    verifier_exception([&]() { gestionnaire.ajouter_carte(carte); }, "Refus doublon id_carte");

    // 4. StockageCsv : sauvegarde, rechargement, format invalide
    const std::filesystem::path tmp_csv =
        std::filesystem::temp_directory_path() / "uin_campus_test_cartes.csv";
    sauvegarder_cartes(tmp_csv, gestionnaire.lister_cartes());
    verifier(std::filesystem::exists(tmp_csv), "Creation fichier CSV si absent");

    const std::vector<Carte> rechargees = charger_cartes(tmp_csv);
    verifier(rechargees.size() == 2, "Rechargement CSV 2 cartes");
    verifier(rechargees[0].id_carte() == "CARTE-T1", "Id carte rechargee exact");
    verifier(rechargees[0].solde().valeur() == 4500, "Solde carte rechargee exact");

    const std::filesystem::path bad_csv =
        std::filesystem::temp_directory_path() / "uin_campus_bad_cartes.csv";
    {
        std::ofstream out(bad_csv);
        out << "id_carte;matricule;profil;etat;solde;depense_jour\n";
        out << "BAD-1;MAT-X;ProfilInconnu;Active;abc;0\n";
    }
    verifier_exception([&]() { (void)charger_cartes(bad_csv); }, "CSV invalide leve exception");

    std::filesystem::remove(tmp_csv);
    std::filesystem::remove(bad_csv);

    std::cout << "\nResultat : " << g_ok << " OK, " << g_ko << " KO\n";
    return (g_ko == 0) ? 0 : 1;
}
