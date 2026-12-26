#include "uincampus/restauration/Carte.hpp"

#include <stdexcept>

namespace uin::restauration {

Carte::Carte(
    std::string id_carte,
    std::string matricule,
    ProfilUsager profil,
    Montant plafond_solde,
    Montant plafond_repas_jour
)
    : id_carte_(std::move(id_carte)),
      matricule_(std::move(matricule)),
      profil_(profil),
      plafond_solde_(plafond_solde),
      plafond_repas_jour_(plafond_repas_jour) {
    if (id_carte_.empty() || matricule_.empty()) {
        throw std::invalid_argument("Identifiant de carte ou matricule vide");
    }
    if (plafond_solde_.est_negatif() || plafond_repas_jour_.est_negatif()) {
        throw std::invalid_argument("Les plafonds doivent etre positifs ou nuls");
    }
}

const std::string& Carte::id_carte() const noexcept { return id_carte_; }
const std::string& Carte::matricule() const noexcept { return matricule_; }
ProfilUsager Carte::profil() const noexcept { return profil_; }
EtatCarte Carte::etat() const noexcept { return etat_; }
Montant Carte::solde() const noexcept { return solde_; }
Montant Carte::depense_jour() const noexcept { return depense_jour_; }
const std::vector<OperationCarte>& Carte::historique() const noexcept { return historique_; }

void Carte::bloquer() {
    etat_ = EtatCarte::Bloquee;
}

void Carte::debloquer() {
    etat_ = EtatCarte::Active;
}

void Carte::recharger(Montant montant) {
    if (etat_ == EtatCarte::Bloquee) {
        throw std::runtime_error("Carte bloquee : rechargement impossible");
    }
    if (montant.est_negatif() || montant.est_nul()) {
        throw std::invalid_argument("Le montant de rechargement doit etre strictement positif");
    }
    Montant nouveau_solde = solde_ + montant;
    if (nouveau_solde > plafond_solde_) {
        throw std::runtime_error("Plafond de solde depasse");
    }
    solde_ = nouveau_solde;
    historique_.push_back(OperationCarte{"RECHARGE", montant, solde_});
}

void Carte::payer_repas(Montant montant) {
    if (etat_ == EtatCarte::Bloquee) {
        throw std::runtime_error("Carte bloquee : paiement impossible");
    }
    if (montant.est_negatif() || montant.est_nul()) {
        throw std::invalid_argument("Le montant du repas doit etre strictement positif");
    }
    if (montant > solde_) {
        throw std::runtime_error("Solde insuffisant");
    }
    Montant nouvelle_depense = depense_jour_ + montant;
    if (nouvelle_depense > plafond_repas_jour_) {
        throw std::runtime_error("Plafond journalier de repas depasse");
    }
    solde_ -= montant;
    depense_jour_ = nouvelle_depense;
    historique_.push_back(OperationCarte{"REPAS", montant, solde_});
}

void Carte::reinitialiser_jour() {
    depense_jour_ = Montant{0};
}

Montant Carte::tarif_par_defaut(ProfilUsager profil) {
    switch (profil) {
        case ProfilUsager::Etudiant:
            return Montant{500};
        case ProfilUsager::Personnel:
            return Montant{1000};
        case ProfilUsager::Invite:
            return Montant{1500};
    }
    return Montant{1500};
}

}
