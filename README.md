# TP4 — Gestion d'un parc informatique (C++17)

Module **Programmation C Avancée et Complexité** — CI1 — ISMAGI — 2026/2027

Application console de gestion d'un parc informatique, en programmation orientée objet C++17 :
encapsulation, constructeurs / destructeurs, membres statiques, héritage, polymorphisme dynamique,
classe abstraite et gestion mémoire avec `std::unique_ptr`.

Auteur : Oumar Mokhtar Moubareck — CI1

## Structure du projet

```
TP_ParcInformatique/
├── Equipement.h / .cpp          # classe de base abstraite + enum class EtatEquipement
├── PosteTravail.h / .cpp        # dérivée : OS, RAM, utilisateur
├── Serveur.h / .cpp             # dérivée : cœurs, stockage, virtualisation
├── EquipementReseau.h / .cpp    # dérivée : ports, débit, IP d'administration
├── ParcInformatique.h / .cpp    # gestionnaire (vector<unique_ptr<Equipement>>)
├── main.cpp                     # scénario complet (partie 6) + tests des parties 2, 3, 4
├── Makefile
├── conception.txt               # diagramme de classes (partie 1.3)
├── Rapport_TP.md                # réponses aux questions + synthèse
├── traces_execution.txt         # trace réelle d'exécution
└── README.md
```

## Compilation et exécution

```bash
make          # compile avec -std=c++17 -Wall -Wextra -Wpedantic (0 avertissement)
make run      # lance le programme
make clean    # supprime les .o et l'exécutable
```

Ou sans Makefile :

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic *.cpp -o gestion_parc && ./gestion_parc
```

## Règles métier implémentées

| Catégorie | Maintenance annuelle |
|---|---|
| Poste de travail | 5 % du prix + 25 si RAM > 32 Go |
| Serveur | 10 % du prix + 15 par cœur au-delà de 16 |
| Équipement réseau | 7 % du prix + 5 par port si débit ≥ 10 Gbps |
| Tout équipement `HORS_SERVICE` | 0 |

- `id` automatique à partir de 1 (attribut statique), jamais modifiable ni copiable.
- Un équipement `HORS_SERVICE` est réformé définitivement (`std::logic_error` si on tente de le réactiver).
- Numéro de série unique dans le parc ; prix > 0 ; année ≥ 1990 ; valeurs numériques spécifiques > 0.

## Vérifications effectuées

- Compilation sans aucun avertissement (`-Wall -Wextra -Wpedantic`).
- Exécution propre sous AddressSanitizer + UndefinedBehaviorSanitizer (aucune fuite, aucun comportement indéfini).
