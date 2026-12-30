
## Persistance CSV (T1)
- Fichiers : `include/uincampus/restauration/StockageCsv.hpp`, `src/StockageCsv.cpp`[cite: 3].
- Séparateur : `;`[cite: 3].
- En-tête et colonnes : `id_carte;matricule;profil;etat;solde;depense_jour`[cite: 3].
- Comportement : création automatique du fichier/dossier parent si absent à la sauvegarde ; exception claire (`std::runtime_error`) si le format est invalide au chargement[cite: 3].

## Gestionnaire en mémoire (T2)
- Fichiers : `include/uincampus/restauration/GestionnaireCartes.hpp`, `src/GestionnaireCartes.cpp`[cite: 3].
- Méthodes : `ajouter_carte` (refus des doublons d'`id_carte`), `trouver_par_id`, `lister_cartes`[cite: 3].

## Cas de test validés (T3 — 21 OK, 0 KO)
- `Montant` : addition `+`, soustraction `-`, formatage FCFA[cite: 3, 17].
- `Carte` : recharge valide, refus recharge négative, paiement repas, mise à jour dépense journalière, refus solde insuffisant, refus plafond journalier dépassé, blocage/déblocage et refus paiement si bloquée[cite: 3, 17].
- `GestionnaireCartes` : liste, recherche existante/absente, refus doublon `id_carte`[cite: 3, 17].
- `StockageCsv` : création CSV si absent, rechargement complet, contrôle `id_carte` et `solde`, exception sur CSV invalide[cite: 3, 17].
