#include "uincampus/restauration/StockageCsv.hpp"

#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace uin::restauration {
namespace {

std::string trim(const std::string& s) {
    const auto debut = s.find_first_not_of(" \t\r\n");
    if (debut == std::string::npos) {
        return {};
    }
    const auto fin = s.find_last_not_of(" \t\r\n");
    return s.substr(debut, fin - debut + 1);
}

std::string profil_vers_texte(ProfilUsager profil) {
    switch (profil) {
        case ProfilUsager::Etudiant:
            return "Etudiant";
        case ProfilUsager::Personnel:
            return "Personnel";
        case ProfilUsager::Invite:
            return "Invite";
    }
    throw std::invalid_argument("ProfilUsager inconnu lors de la sauvegarde CSV");
}

ProfilUsager texte_vers_profil(const std::string& texte) {
    const std::string v = trim(texte);
    if (v == "Etudiant") {
        return ProfilUsager::Etudiant;
    }
    if (v == "Personnel") {
        return ProfilUsager::Personnel;
    }
    if (v == "Invite") {
        return ProfilUsager::Invite;
    }
    throw std::runtime_error("CSV invalide : profil inconnu '" + texte + "'");
}

std::string etat_vers_texte(EtatCarte etat) {
    switch (etat) {
        case EtatCarte::Active:
            return "Active";
        case EtatCarte::Bloquee:
            return "Bloquee";
    }
    throw std::invalid_argument("EtatCarte inconnu lors de la sauvegarde CSV");
}

EtatCarte texte_vers_etat(const std::string& texte) {
    const std::string v = trim(texte);
    if (v == "Active") {
        return EtatCarte::Active;
    }
    if (v == "Bloquee") {
        return EtatCarte::Bloquee;
    }
    throw std::runtime_error("CSV invalide : etat inconnu '" + texte + "'");
}

std::int64_t parser_entier_64(const std::string& texte, const std::string& champ, int num_ligne) {
    const std::string v = trim(texte);
    if (v.empty()) {
        throw std::runtime_error("CSV invalide ligne " + std::to_string(num_ligne) +
                               " : champ '" + champ + "' vide");
    }
    std::size_t pos = 0;
    long long valeur = 0;
    try {
        valeur = std::stoll(v, &pos, 10);
    } catch (...) {
        throw std::runtime_error("CSV invalide ligne " + std::to_string(num_ligne) +
                               " : entier invalide pour '" + champ + "'");
    }
    if (pos != v.size()) {
        throw std::runtime_error("CSV invalide ligne " + std::to_string(num_ligne) +
                               " : caracteres inattendus dans '" + champ + "'");
    }
    return static_cast<std::int64_t>(valeur);
}

}  // namespace

void sauvegarder_cartes(const std::filesystem::path& chemin,
                        const std::vector<Carte>& cartes) {
    if (chemin.has_parent_path()) {
        std::filesystem::create_directories(chemin.parent_path());
    }

    std::ofstream out(chemin, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier CSV en ecriture : " +
                               chemin.string());
    }

    out << "id_carte;matricule;profil;etat;solde;depense_jour\n";
    for (const Carte& carte : cartes) {
        out << carte.id_carte() << ';'
            << carte.matricule() << ';'
            << profil_vers_texte(carte.profil()) << ';'
            << etat_vers_texte(carte.etat()) << ';'
            << carte.solde().valeur() << ';'
            << carte.depense_jour().valeur() << '\n';
    }
}

std::vector<Carte> charger_cartes(const std::filesystem::path& chemin) {
    std::ifstream in(chemin);
    if (!in.is_open()) {
        throw std::runtime_error("Impossible d'ouvrir le fichier CSV en lecture : " +
                               chemin.string());
    }

    std::vector<Carte> cartes;
    std::string ligne;
    int num_ligne = 0;
    bool en_tete_vue = false;

    while (std::getline(in, ligne)) {
        ++num_ligne;
        const std::string propre = trim(ligne);
        if (propre.empty()) {
            continue;
        }
        if (!en_tete_vue && propre.rfind("id_carte;", 0) == 0) {
            en_tete_vue = true;
            continue;
        }
        en_tete_vue = true;

        std::vector<std::string> colonnes;
        std::stringstream ss(ligne);
        std::string cellule;
        while (std::getline(ss, cellule, ';')) {
            colonnes.push_back(cellule);
        }
        if (colonnes.size() != 6) {
            throw std::runtime_error("CSV invalide ligne " + std::to_string(num_ligne) +
                                   " : 6 colonnes attendues, recues " +
                                   std::to_string(colonnes.size()));
        }

        const std::string id_carte = trim(colonnes[0]);
        const std::string matricule = trim(colonnes[1]);
        if (id_carte.empty() || matricule.empty()) {
            throw std::runtime_error("CSV invalide ligne " + std::to_string(num_ligne) +
                                   " : id_carte ou matricule vide");
        }

        const ProfilUsager profil = texte_vers_profil(colonnes[2]);
        const EtatCarte etat = texte_vers_etat(colonnes[3]);
        const auto solde = parser_entier_64(colonnes[4], "solde", num_ligne);
        const auto depense_jour = parser_entier_64(colonnes[5], "depense_jour", num_ligne);
        (void)depense_jour;

        Carte carte(id_carte, matricule, profil);
        if (solde > 0) {
            carte.recharger(Montant{solde});
        }
        if (etat == EtatCarte::Bloquee) {
            carte.bloquer();
        }
        cartes.push_back(carte);
    }

    return cartes;
}

}  // namespace uin::restauration
