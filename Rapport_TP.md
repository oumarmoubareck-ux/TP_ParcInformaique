# Rapport de TP — Gestion d'un parc informatique (C++17)

**Module :** Programmation C Avancée et Complexité — CI1 — 2026/2027
**Auteur :** Oumar Mokhtar Moubareck — CI1

---

## Partie 1 — Analyse et modélisation

### 1.1 C modulaire vs C++ orienté objet

**a) Représentation des types d'équipements en C.**
On aurait écrit une `struct Equipement` avec les champs communs, un champ `type` (enum) et une `union` contenant les champs propres à chaque catégorie (ou trois structures distinctes sans lien entre elles).
Problèmes :
- *Sécurité mémoire* : rien n'empêche de lire `u.serveur.nbCoeurs` alors que l'objet est un poste de travail (interprétation erronée des octets, comportement indéfini). Les chaînes sont des `char[]` de taille fixe (`strcpy` → débordement) et la mémoire est gérée à la main (`malloc`/`free`, fuites, double libération).
- *Lisibilité* : des `switch (e->type)` dispersés partout, un champ `type` à tenir synchronisé avec la `union`, et des structures dont tous les champs sont publics.

**b) Calcul du coût de maintenance en C.**
Une fonction `double cout_maintenance(const Equipement* e)` avec un `switch (e->type)` qui applique la formule de chaque catégorie (et un test `HORS_SERVICE` au début).
Ajouter un `Onduleur` oblige à : ajouter une valeur à l'enum, un membre à l'union, **modifier cette fonction** et toutes les autres fonctions à `switch` (affichage, saisie, etc.), puis tout recompiler. Un `case` oublié compile très bien et donne un résultat faux : le code existant n'est pas « fermé à la modification ».

**c) Encapsulation et règle « HORS_SERVICE est définitif ».**
Avec une `struct` C, le champ `etat` est accessible partout : n'importe quel code peut écrire `e->etat = EN_SERVICE`, la règle n'existe que « par convention ». En C++, `etat_` est `private` : la seule porte d'entrée est `changerEtat()`, qui refuse (`std::logic_error`) toute modification d'un équipement déjà réformé. La règle est écrite à un seul endroit et le compilateur interdit de la contourner.

### 1.2 Classes et responsabilités

| Classe | Rôle | Attributs | Méthodes principales |
|---|---|---|---|
| `EtatEquipement` (enum class) | Type fortement typé des états | `EN_SERVICE`, `EN_MAINTENANCE`, `HORS_SERVICE` | `etatToString()` (fonction utilitaire) |
| `Equipement` (**abstraite**) | Factorise ce qui est commun à tout matériel | **Communs :** `id`, `numeroSerie`, `marque`, `modele`, `anneeAcquisition`, `prixAchat`, `etat` ; statiques `prochainId`, `nbEquipementsActifs` | getters `const`, setters contrôlés, `changerEtat()`, `afficherInfos()`, `calculerCoutMaintenance() = 0`, `getCategorie() = 0`, destructeur virtuel |
| `PosteTravail` | Ordinateur d'un collaborateur | **Propres :** `os`, `ramGo`, `utilisateur` | `affecterUtilisateur()`, coût de maintenance, affichage |
| `Serveur` | Machine d'hébergement / calcul | **Propres :** `nbCoeurs`, `stockageTo`, `estVirtualise` | coût de maintenance, affichage |
| `EquipementReseau` | Commutateur, routeur, borne | **Propres :** `nbPorts`, `debitGbps`, `adresseIP` | coût de maintenance, affichage |
| `ParcInformatique` | Gère la collection d'équipements | `vector<unique_ptr<Equipement>>` | `ajouterEquipement`, `rechercherParId`, `rechercherParNumeroSerie`, `supprimerEquipement`, `afficherInventaire`, `afficherParEtat`, `calculerCoutTotalAcquisition`, `calculerCoutTotalMaintenance` |

### 1.3 Schéma d'architecture

Voir `conception.txt`. En résumé : `PosteTravail`, `Serveur` et `EquipementReseau` **héritent** publiquement de `Equipement` (abstraite) ; `ParcInformatique` est en **composition** avec `Equipement` (relation 1 → 0..\*, le parc possède ses équipements via `unique_ptr`).

```
              Equipement (abstraite)
                    ^
   +----------------+----------------+
PosteTravail      Serveur      EquipementReseau

ParcInformatique <>----- 0..* ----- Equipement
```

---

## Partie 2 — Encapsulation

**2.2 Quels getters sont `const`, et pourquoi ?**
*Tous* les getters (`getId`, `getNumeroSerie`, `getPrixAchat`, `getEtat`…), ainsi que `afficherInfos()`, `calculerCoutMaintenance()` et `getCategorie()`, car ils ne modifient pas l'état logique de l'objet. Conséquences : on peut les appeler sur un objet `const` ou via une `const Equipement&` / `const Equipement*` (par exemple dans `ParcInformatique::calculerCoutTotalMaintenance() const`), et le compilateur détecte toute modification accidentelle.

**2.3 Pourquoi pas de `setId(int)` ?**
Un **invariant de classe** est une propriété qui doit être vraie pendant toute la vie de l'objet. Ici : « l'identifiant est unique, positif et ne change jamais ». Un `setId` public permettrait de créer deux équipements de même id ou de changer un id déjà utilisé comme clé (recherche, suppression), donc de casser l'invariant depuis l'extérieur. L'id n'est affecté que par le constructeur, à partir du compteur statique `prochainId` ; la classe seule garantit donc l'invariant.

---

## Partie 3 — Constructeurs et destructeurs

**3.4 Liste d'initialisation vs affectation dans le corps.**
Dans la liste d'initialisation, le membre est **construit directement** avec sa valeur. Dans le corps `{ ... }`, le membre a déjà été construit (par défaut) *avant* l'entrée dans le corps, puis il est **réaffecté** : c'est un travail double (et impossible dans certains cas).
La liste d'initialisation est **strictement obligatoire** pour :
1. les membres `const` ou de type référence (ils ne peuvent qu'être initialisés, jamais affectés) ;
2. les membres ou classes de base **sans constructeur par défaut** (ex. `Equipement(numeroSerie, …)` appelé depuis `Serveur`).

Elle sert aussi ici à valider les préconditions avant qu'un id soit consommé (`id_` est déclaré en dernier : si une validation lève une exception, aucun id n'est gaspillé).

---

## Partie 4 — Héritage

**4.4 Rôle de `protected` et pourquoi préférer `private` + accesseurs.**
`protected` rend un membre accessible aux classes dérivées (mais pas au code extérieur). Mettre tous les attributs en `protected` revient à les rendre *publics pour toute la hiérarchie* : n'importe quelle classe dérivée (présente ou future) peut les modifier et violer les invariants (par exemple écrire un prix négatif ou contourner `changerEtat`). En gardant les attributs `private` et en n'exposant que des accesseurs, on conserve le contrôle dans la classe mère, on peut changer la représentation interne sans casser les classes dérivées (couplage faible), et les règles de validation restent centralisées. Dans ce projet, les classes dérivées utilisent `getPrixAchat()`, `estHorsService()`, etc.

---

## Partie 5 — Polymorphisme

**5.2 Destructeur non virtuel.**
Supprimer un `Serveur` via un `Equipement*` dont le destructeur n'est pas `virtual` est un **comportement indéfini** (norme C++). En pratique, seul `~Equipement()` est appelé : la partie `Serveur` n'est jamais détruite proprement, donc ses ressources (chaînes, mémoire dynamique éventuelle) sont **fuitées** ; selon l'implémentation, on peut aussi avoir une corruption du tas (taille libérée ≠ taille allouée). Avec `virtual ~Equipement()`, l'appel est résolu dynamiquement : `~Serveur()` puis `~Equipement()`.

**5.4 Extensibilité (principe Ouvert/Fermé).**
Pour ajouter des `ImprimanteReseau`, **aucune modification de `ParcInformatique`** : il suffit de créer `ImprimanteReseau.h/.cpp`, une classe qui hérite de `Equipement` et implémente `calculerCoutMaintenance()`, `getCategorie()` et (au besoin) `afficherInfos()`, puis de l'instancier dans `main` (`make_unique<ImprimanteReseau>(…)`). Le parc ne manipule que l'interface abstraite `Equipement` : il est *ouvert à l'extension* (nouvelles classes) et *fermé à la modification* (son code ne change pas). En C modulaire il aurait fallu modifier chaque `switch`.

---

## Partie 6 — Complexité et synthèse

Le scénario de test complet et ses traces se trouvent dans `main.cpp` et `traces_execution.txt`.

**6.2 a) Complexités dans le pire des cas (`std::vector`, n équipements).**

| Opération | Complexité | Justification |
|---|---|---|
| `ajouterEquipement` | **O(n)** | vérification d'unicité du numéro de série par parcours linéaire ; le `push_back` seul est O(1) amorti |
| `rechercherParId` | **O(n)** | parcours linéaire (`std::find_if`) |
| `supprimerEquipement` | **O(n)** | recherche O(n) + décalage des éléments dans `erase` O(n) |
| `calculerCoutTotalMaintenance` | **O(n)** | n appels virtuels, chacun en O(1) |

**b) n = 500 000, recherche par id fréquente.**
Je recommande `std::unordered_map<int, std::unique_ptr<Equipement>>` : recherche en **O(1) en moyenne** (O(n) dans le pire cas théorique, très improbable avec une bonne fonction de hachage). Si l'on veut une borne garantie (et un parcours trié par id), `std::map` offre **O(log n)** (≈ 19 comparaisons pour 500 000). On peut aussi indexer les numéros de série (`unordered_set` / `unordered_map`) pour rendre l'ajout O(1) en moyenne.

**c) Appel virtuel vs parcours.**
Un appel virtuel coûte un **surcoût constant** (lecture du pointeur de vtable puis saut indirect, empêche souvent l'inlining) : c'est un coût d'exécution par appel, indépendant de n. La complexité du parcours est une **loi de croissance asymptotique** en fonction de n : n appels à O(1) donnent O(n). Le polymorphisme change la constante, pas l'ordre de grandeur.

### 6.3 Synthèse comparative C modulaire / C++ orienté objet

L'architecture C++ obtenue apporte des gains nets sur les quatre critères, au prix d'une conception initiale plus réfléchie.
- **Sécurité des données :** en C, les champs d'une `struct` sont modifiables par tout le monde et une `union` n'offre aucun contrôle de type. En C++, les attributs sont privés, les invariants (prix > 0, id unique, réforme définitive) sont garantis par les constructeurs et les mutateurs.
- **Lisibilité :** le C disperse des `switch` sur un champ `type` dans tout le code. En C++, chaque classe regroupe ses données et ses comportements ; l'appel `e->calculerCoutMaintenance()` est uniforme.
- **Gestion de la mémoire :** en C, `malloc`/`free` manuels, tableaux de taille fixe, risques de fuites et de débordements. En C++, RAII : `std::string`, `std::vector` et `std::unique_ptr` libèrent tout automatiquement, le destructeur virtuel assure la destruction correcte.
- **Facilité d'évolution :** ajouter un type de matériel en C impose de modifier toutes les fonctions à `switch`. En C++, on ajoute une classe dérivée sans toucher à `ParcInformatique` (principe Ouvert/Fermé).
- **Contrepartie :** le coût des appels virtuels est négligeable ici ; en revanche, il faut maîtriser le cycle de vie des objets (copie, destruction, ownership).
