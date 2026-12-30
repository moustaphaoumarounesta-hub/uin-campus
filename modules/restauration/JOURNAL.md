# Journal de bord — Module Restauration (`uin-campus`)

## 2026-12-26
- Mise en place de `CMakeLists.txt`, `Montant` (`Montant.hpp` / `Montant.cpp`) et CLI de base (`fb933fb`).

## 2026-12-27
- Ajout et validation de `Carte` (`RES-01` à `RES-05` : recharge 5000 FCFA, repas 500 FCFA, blocage vérifié, historique) (`8a13359`).
- Préparation du guide PDF `guide_binome_restauration.pdf` pour Abdoul Nasser.

## 28 décembre 2026 — Abdoul Nasser
- Création de `StockageCsv.hpp` et `StockageCsv.cpp` (séparateur `;`, création automatique du fichier/dossier si absent, exceptions sur format CSV invalide).
- Création de `GestionnaireCartes.hpp` et `GestionnaireCartes.cpp` (gestion en mémoire, refus des doublons d'`id_carte`, recherche et listing).
- Ajout des tests unitaires dans `tests/test_restauration.cpp` et mise à jour de `CMakeLists.txt` (`uincampus_restauration` + `uin-restauration-tests`).
- Compilation C++20 (`-Wall -Wextra`) validée et exécution des tests : **21 OK, 0 KO**.
- Branche de travail : `feat/restauration-persistance-tests`.
