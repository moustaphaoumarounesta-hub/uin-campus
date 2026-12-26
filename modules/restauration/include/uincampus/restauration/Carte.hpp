#pragma once

#include "uincampus/restauration/Montant.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace uin::restauration {

enum class ProfilUsager {
    Etudiant,
    Personnel,
    Invite
};

enum class EtatCarte {
    Active,
    Bloquee
};

struct OperationCarte {
    std::string type;
    Montant montant;
    Montant solde_apres;
};

class Carte {
public:
    Carte(
        std::string id_carte,
        std::string matricule,
        ProfilUsager profil,
        Montant plafond_solde = Montant{100000},
        Montant plafond_repas_jour = Montant{5000}
    );

    [[nodiscard]] const std::string& id_carte() const noexcept;
    [[nodiscard]] const std::string& matricule() const noexcept;
    [[nodiscard]] ProfilUsager profil() const noexcept;
    [[nodiscard]] EtatCarte etat() const noexcept;
    [[nodiscard]] Montant solde() const noexcept;
    [[nodiscard]] Montant depense_jour() const noexcept;
    [[nodiscard]] const std::vector<OperationCarte>& historique() const noexcept;

    void bloquer();
    void debloquer();
    void recharger(Montant montant);
    void payer_repas(Montant montant);
    void reinitialiser_jour();

    [[nodiscard]] static Montant tarif_par_defaut(ProfilUsager profil);

private:
    std::string id_carte_;
    std::string matricule_;
    ProfilUsager profil_;
    EtatCarte etat_{EtatCarte::Active};
    Montant solde_{0};
    Montant plafond_solde_;
    Montant plafond_repas_jour_;
    Montant depense_jour_{0};
    std::vector<OperationCarte> historique_;
};

}
