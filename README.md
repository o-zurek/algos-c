# algos-c

[![CI](https://github.com/o-zurek/algos-c/actions/workflows/ci.yml/badge.svg)](https://github.com/o-zurek/algos-c/actions/workflows/ci.yml)
![C11](https://img.shields.io/badge/C-C11-00599C?logo=c&logoColor=white)
![Licence](https://img.shields.io/badge/licence-MIT-green)

Structures de données et algorithmes classiques, **écrits à la main en C** pour comprendre ce qui se passe sous le
capot : mémoire, pointeurs, complexité. Aucune dépendance externe.

Le projet contient :

- une **bibliothèque** : tableau dynamique, liste chaînée, tas binaire, arbre binaire de recherche, graphe
  (parcours en largeur et en profondeur, **Dijkstra**), tris (insertion, fusion, rapide) et recherche dichotomique ;
- un **programme** `metro` qui calcule un itinéraire dans un réseau de transport en utilisant cette bibliothèque ;
- des **tests** qui vérifient les algorithmes, y compris contre des implémentations de référence ;
- **deux exercices** corrigés (file, table de hachage) pour s'entraîner.

## Démonstration

```
$ make demo
Itinéraire de Centrale à Aéroport (le plus rapide)
    0 min  Centrale
    4 min  Université
   10 min  Hôpital
   17 min  Technopole
   21 min  Aéroport
Total : 21 min, 4 trajets

Itinéraire de Centrale à Aéroport (le moins de trajets)
    0 min  Centrale
   12 min  Port
   22 min  Aéroport
Total : 22 min, 2 trajets
```

Deux critères, deux résultats différents : **Dijkstra** minimise la durée (21 min en 4 trajets), le **parcours en
largeur** minimise le nombre de trajets (2 trajets, mais 22 min). Le réseau est fictif (`data/reseau.txt`).

## Démarrage

Il faut un compilateur C et `make` : sous Linux et macOS ils sont déjà là ou s'installent en une commande.
**Sous Windows, le plus simple est WSL** (un Linux intégré à Windows) :

```bash
wsl --install
```

Cette commande se tape dans PowerShell ; redémarrez ensuite le PC, ouvrez « Ubuntu » dans le menu Démarrer et
installez les outils :

```bash
sudo apt update && sudo apt install -y build-essential valgrind git
```

Aucune installation n'est nécessaire avec **GitHub Codespaces** (bouton « Code » du dépôt, onglet « Codespaces »).

Puis :

```bash
git clone https://github.com/o-zurek/algos-c.git
cd algos-c
make test     # compile et lance tous les tests
make demo     # lance l'exemple d'itinéraire
```

| Commande | Effet |
|---|---|
| `make` | compile la bibliothèque et `metro` dans `build/release/` |
| `make test` | tests avec détection d'erreurs mémoire (AddressSanitizer + UBSan) |
| `make memcheck` | mêmes tests sous Valgrind (fuites, accès invalides) |
| `make demo` | exemple d'itinéraire |
| `make exercise-queue` / `exercise-hashmap` | teste **votre** solution d'un exercice |
| `make solution-queue` / `solution-hashmap` | teste la solution fournie |

Utiliser le programme sur un autre réseau :

```bash
build/release/metro data/reseau.txt Zoo Théâtre
build/release/metro data/reseau.txt Zoo Théâtre --arrets
```

Le fichier de réseau contient une ligne par trajet : `stationA;stationB;minutes`.

## Notions clés (à savoir expliquer)

### Mémoire : pile, tas, `malloc` et `free`

Les variables locales vivent sur la **pile** et disparaissent à la fin de la fonction. Pour des données dont la
taille n'est pas connue à l'avance, on demande de la mémoire au **tas** avec `malloc`, et on doit la rendre avec
`free`. Oublier le `free` crée une **fuite** ; utiliser un bloc après l'avoir libéré est un **bug grave** (et une
faille de sécurité classique). Chaque module a une fonction `*_free` et les tests vérifient qu'aucune mémoire n'est
perdue.

### Le piège de `realloc`

Dans `vec_push` (`src/vec.c`), le résultat de `realloc` est rangé dans une variable **à part** : s'il échoue,
il renvoie `NULL`, et écrire directement dans `v->data` ferait perdre l'ancien bloc.

### Tableau dynamique : coût amorti

Quand le tableau est plein, sa capacité est **doublée**. Une copie coûte O(n), mais elle n'arrive qu'après n ajouts :
en moyenne chaque ajout coûte O(1). Ajouter une case à la fois donnerait O(n²) au total.

### Pointeur de pointeur (`bst.c`, `list.c`)

Pour insérer ou supprimer dans un arbre, on garde un `BstNode **link` : l'**adresse du pointeur** à modifier (la
racine, ou le champ `left`/`right` d'un nœud). Quand on atteint un `NULL`, c'est exactement là qu'on branche le nouveau
nœud : plus besoin de variable « parent » ni de cas particulier pour la racine.

### Tas binaire et file de priorité

Un arbre binaire complet stocké dans un tableau (parent de `i` : `(i-1)/2`). Invariant : un parent est toujours plus
petit que ses enfants, donc le minimum est en position 0. `push` fait **remonter** l'élément, `pop` fait
**descendre** le dernier élément placé à la racine : O(log n).

### Dijkstra

On maintient pour chaque sommet la meilleure distance connue. On prend toujours le sommet **non traité le plus
proche** (grâce au tas), et on regarde si passer par lui améliore la distance de ses voisins. Complexité :
O((sommets + arêtes) log sommets).

L'algorithme est **faux avec des poids négatifs** : un sommet déjà traité pourrait être amélioré plus tard par un
détour négatif. La bibliothèque refuse donc les arêtes de poids négatif (`graph_add_edge` retourne `false`).

Dans le code, une entrée « périmée » du tas (une distance déjà améliorée depuis) est simplement ignorée au moment du
`pop` : c'est plus simple que de modifier une priorité déjà présente dans le tas.

### BFS contre Dijkstra

Le parcours en largeur compte les **arêtes** (il traite toutes les arêtes comme égales) ; Dijkstra additionne les
**poids**. Sur un graphe sans poids, les deux donnent le même résultat. Voir la démonstration ci-dessus.

### Tri rapide robuste

Un tri rapide naïf devient O(n²) sur un tableau déjà trié ou plein de doublons. Ici : pivot choisi parmi **trois
valeurs** (médiane de 3), partition en **trois zones** (plus petit / égal / plus grand, ce qui règle le cas des
doublons), récursion sur la **plus petite** partie seulement (pile en O(log n)), et tri par insertion pour les petits
morceaux. Les tests incluent des entrées de 300 000 éléments qui feraient s'effondrer une version naïve.

## Complexités

| Structure / algorithme | Opération | Coût |
|---|---|---|
| Tableau dynamique | accès / ajout en fin | O(1) / O(1) amorti |
| Liste chaînée | ajout début ou fin / recherche / suppression | O(1) / O(n) / O(n) |
| Tas binaire | ajout / retrait du minimum / lecture du minimum | O(log n) / O(log n) / O(1) |
| Arbre binaire de recherche | recherche, insertion, suppression | O(h), de O(log n) à O(n) selon l'équilibre |
| BFS / DFS | parcours | O(S + A) |
| Dijkstra (avec tas) | plus courts chemins | O((S + A) log S) |
| Tri insertion | moyenne / pire cas | O(n²) |
| Tri fusion | tous les cas | O(n log n), mémoire O(n) |
| Tri rapide | moyenne | O(n log n) |
| Recherche dichotomique | recherche | O(log n) |

S = nombre de sommets, A = nombre d'arêtes, h = hauteur de l'arbre.

## Qualité du code

- **Compilation stricte** : `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`, et `-Werror` en intégration continue.
- **AddressSanitizer + UBSan** (`make test`) : détectent dépassements de tampon, utilisation après libération, fuites,
  débordements d'entiers.
- **Valgrind** (`make memcheck`) : seconde vérification, indépendante.
- **Tests de référence** : les tris sont comparés à `qsort`, Dijkstra à Bellman-Ford sur 300 graphes aléatoires,
  l'arbre à un simple tableau de booléens sur 20 000 opérations aléatoires.
- **Les tests testent-ils vraiment ?** J'ai injecté volontairement des bugs dans le code (oubli de mise à jour de
  `tail`, mauvaise comparaison dans le tas, borne fausse dans la recherche dichotomique…) : chacun a fait échouer au
  moins un test.
- **Intégration continue** (GitHub Actions) : gcc et clang, tests, Valgrind, démonstration, et vérification que les
  solutions des exercices passent leurs tests.

## Exercices

Deux exercices pour s'entraîner à écrire soi-même les structures :

1. **File (FIFO)** : `exercises/queue/queue.c`, une liste chaînée avec `head` et `tail`.
2. **Table de hachage** : `exercises/hashmap/hashmap.c`, avec fonction de hachage, gestion des collisions et
   redimensionnement.

Chaque fichier contient des consignes détaillées et des `TODO`. Complétez-le puis lancez :

```bash
make exercise-queue
make exercise-hashmap
```

Les messages d'erreur nomment le cas qui échoue. Les solutions sont dans `solutions/` : ne les regardez qu'après avoir
essayé.

**Pour aller plus loin :** dans `apps/metro.c`, la recherche d'une station par son nom parcourt un tableau (O(n)).
Remplacez-la par votre table de hachage pour passer à O(1).

## Structure

```
├── include/algos/   interfaces publiques (.h), documentées
├── src/             implémentations
├── apps/metro.c     programme d'itinéraires
├── data/reseau.txt  réseau de démonstration
├── tests/           un fichier de test par module + mini-framework (test.h)
├── exercises/       sujets des exercices et leurs tests
├── solutions/       corrigés
└── Makefile
```

```mermaid
flowchart LR
    metro[apps/metro.c] --> graph
    graph --> heap
    graph --> vec
    bst --> vec
    sort
    list
```

## Limites et pistes d'amélioration

- L'arbre binaire de recherche n'est **pas équilibré** : insérer des clés triées le fait dégénérer en liste. Piste :
  AVL ou arbre rouge-noir.
- `bst_height` et `bst_inorder` sont récursifs : sur un arbre dégénéré de plusieurs centaines de milliers de nœuds,
  la pile pourrait déborder (l'insertion, la recherche, la suppression et la libération, elles, sont itératives).
- Les structures stockent des `int`. Piste : généraliser avec `void *` et des fonctions de comparaison, comme `qsort`.
- Piste : algorithme A*, tri par tas, détection de cycles, composantes connexes, arbre couvrant minimal.

## Licence

[MIT](LICENSE)
