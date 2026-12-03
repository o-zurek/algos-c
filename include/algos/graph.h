#ifndef ALGOS_GRAPH_H
#define ALGOS_GRAPH_H

/*
 * Graphe pondéré représenté par LISTES D'ADJACENCE.
 *
 * Les sommets sont numérotés de 0 à n-1. Pour chaque sommet, on garde la
 * liste chaînée de ses arêtes sortantes. Mémoire : O(sommets + arêtes),
 * bien mieux qu'une matrice n×n quand le graphe est peu dense (un réseau de
 * transport, par exemple).
 */

#include "algos/vec.h"

#include <stdbool.h>
#include <stdint.h>

#define GRAPH_INF INT64_MAX /* « distance infinie » : sommet inatteignable */

typedef struct Edge {
    int to;
    int weight; /* toujours >= 0 */
    struct Edge *next;
} Edge;

typedef struct {
    int n;      /* nombre de sommets */
    Edge **adj; /* adj[u] = première arête sortant de u */
} Graph;

bool graph_init(Graph *g, int n);
void graph_free(Graph *g);

/* Arête orientée from -> to. false si indices invalides, poids négatif
 * ou mémoire insuffisante. */
bool graph_add_edge(Graph *g, int from, int to, int weight);

/* Arête dans les deux sens (a <-> b). Tout ou rien. */
bool graph_add_undirected(Graph *g, int a, int b, int weight);

/*
 * Parcours en largeur (BFS) depuis src : nombre MINIMAL d'arêtes jusqu'à
 * chaque sommet, sans tenir compte des poids.
 *   dist[v] = nombre d'arêtes, ou -1 si v est inatteignable
 *   prev[v] = sommet précédent sur un plus court chemin (peut être NULL)
 * dist et prev doivent contenir g->n éléments.
 */
bool graph_bfs(const Graph *g, int src, int *dist, int *prev);

/* Parcours en profondeur (DFS) : écrit dans `order` les sommets atteignables
 * depuis src, dans l'ordre de visite. */
bool graph_dfs(const Graph *g, int src, Vec *order);

/*
 * Algorithme de Dijkstra : plus courts chemins PONDÉRÉS depuis src.
 *   dist[v] = distance minimale, ou GRAPH_INF si inatteignable
 *   prev[v] = sommet précédent sur le chemin, -1 sinon (prev peut être NULL)
 * Fonctionne parce que tous les poids sont >= 0 (voir README).
 */
bool graph_dijkstra(const Graph *g, int src, int64_t *dist, int *prev);

/*
 * Reconstruit le chemin src -> dst à partir du tableau prev.
 * Écrit les sommets dans out (capacité cap) et retourne leur nombre,
 * ou -1 si dst est inatteignable ou si out est trop petit.
 */
int graph_path(const int *prev, int src, int dst, int *out, int cap);

#endif
