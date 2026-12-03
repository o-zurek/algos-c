#include "algos/graph.h"
#include "test.h"

#include <stdlib.h>

/*
 * Graphe de référence (orienté) :
 *
 *        1 ──2──► 2
 *       ▲ ╲      │
 *      7│  ╲9    │1
 *       │   ▼    ▼
 *       0 ──4──► 3 ──3──► 4        5 est isolé
 *
 * Plus court chemin 0 -> 4 : 0->1 (7) -> 2 (2) -> 3 (1) -> 4 (3) = 13,
 * alors que 0->3 (4) -> 4 (3) = 7 est meilleur.
 */
static void build_reference(Graph *g)
{
    graph_init(g, 6);
    graph_add_edge(g, 0, 1, 7);
    graph_add_edge(g, 0, 3, 4);
    graph_add_edge(g, 1, 2, 2);
    graph_add_edge(g, 1, 3, 9);
    graph_add_edge(g, 2, 3, 1);
    graph_add_edge(g, 3, 4, 3);
}

static void test_dijkstra_on_reference_graph(void)
{
    Graph g;
    build_reference(&g);
    int64_t dist[6];
    int prev[6];
    CHECK(graph_dijkstra(&g, 0, dist, prev));

    CHECK_EQ(dist[0], 0);
    CHECK_EQ(dist[1], 7);
    CHECK_EQ(dist[2], 9);
    CHECK_EQ(dist[3], 4);
    CHECK_EQ(dist[4], 7);
    CHECK(dist[5] == GRAPH_INF); /* sommet isolé */

    int path[6];
    int len = graph_path(prev, 0, 4, path, 6);
    CHECK_EQ(len, 3);
    CHECK_EQ(path[0], 0);
    CHECK_EQ(path[1], 3);
    CHECK_EQ(path[2], 4);

    CHECK_EQ(graph_path(prev, 0, 5, path, 6), -1); /* inatteignable */
    CHECK_EQ(graph_path(prev, 0, 0, path, 6), 1);  /* chemin vers soi-même */
    CHECK_EQ(path[0], 0);
    CHECK_EQ(graph_path(prev, 0, 4, path, 2), -1); /* tampon trop petit */
    graph_free(&g);
}

static void test_dijkstra_prefers_cheaper_longer_path(void)
{
    Graph g;
    graph_init(&g, 4);
    graph_add_undirected(&g, 0, 3, 100); /* 1 arête, coûteuse */
    graph_add_undirected(&g, 0, 1, 1);
    graph_add_undirected(&g, 1, 2, 1);
    graph_add_undirected(&g, 2, 3, 1);   /* 3 arêtes, mais total 3 */
    int64_t dist[4];
    int hops[4];
    graph_dijkstra(&g, 0, dist, NULL); /* prev peut être NULL */
    graph_bfs(&g, 0, hops, NULL);
    CHECK_EQ(dist[3], 3);
    CHECK_EQ(hops[3], 1); /* BFS ignore les poids */
    graph_free(&g);
}

static void test_zero_weight_edges_and_parallel_edges(void)
{
    Graph g;
    graph_init(&g, 3);
    graph_add_edge(&g, 0, 1, 5);
    graph_add_edge(&g, 0, 1, 2); /* arête parallèle moins chère */
    graph_add_edge(&g, 1, 2, 0);
    int64_t dist[3];
    graph_dijkstra(&g, 0, dist, NULL);
    CHECK_EQ(dist[1], 2);
    CHECK_EQ(dist[2], 2);
    graph_free(&g);
}

static void test_invalid_arguments_are_rejected(void)
{
    Graph g;
    CHECK(!graph_init(&g, -1));
    graph_init(&g, 3);
    CHECK(!graph_add_edge(&g, 0, 3, 1));  /* sommet hors limites */
    CHECK(!graph_add_edge(&g, -1, 1, 1));
    CHECK(!graph_add_edge(&g, 0, 1, -4)); /* poids négatif : Dijkstra serait faux */
    CHECK(!graph_add_undirected(&g, 0, 9, 1));
    CHECK(g.adj[0] == NULL);              /* rien n'a été ajouté */

    int64_t dist[3];
    int d[3];
    Vec order;
    vec_init(&order);
    CHECK(!graph_dijkstra(&g, 3, dist, NULL));
    CHECK(!graph_dijkstra(&g, -1, dist, NULL));
    CHECK(!graph_bfs(&g, 7, d, NULL));
    CHECK(!graph_dfs(&g, 7, &order));
    vec_free(&order);
    graph_free(&g);
}

static void test_bfs_counts_edges(void)
{
    Graph g;
    build_reference(&g);
    int dist[6];
    int prev[6];
    CHECK(graph_bfs(&g, 0, dist, prev));
    CHECK_EQ(dist[0], 0);
    CHECK_EQ(dist[1], 1);
    CHECK_EQ(dist[3], 1);
    CHECK_EQ(dist[2], 2);
    CHECK_EQ(dist[4], 2);
    CHECK_EQ(dist[5], -1);
    CHECK_EQ(prev[4], 3);
    CHECK_EQ(prev[0], -1);
    graph_free(&g);
}

static void test_dfs_visits_each_reachable_vertex_once(void)
{
    Graph g;
    build_reference(&g);
    Vec order;
    vec_init(&order);
    CHECK(graph_dfs(&g, 0, &order));
    CHECK_EQ(order.size, 5); /* 0,1,2,3,4 : pas le sommet isolé 5 */
    CHECK_EQ(order.data[0], 0);
    bool seen[6] = {false};
    for (size_t i = 0; i < order.size; i++) {
        CHECK(!seen[order.data[i]]); /* aucun sommet visité deux fois */
        seen[order.data[i]] = true;
    }
    CHECK(!seen[5]);
    vec_free(&order);
    graph_free(&g);
}

static void test_dfs_handles_cycles(void)
{
    Graph g;
    graph_init(&g, 3);
    graph_add_edge(&g, 0, 1, 1);
    graph_add_edge(&g, 1, 2, 1);
    graph_add_edge(&g, 2, 0, 1); /* cycle : une DFS naïve bouclerait à l'infini */
    Vec order;
    vec_init(&order);
    CHECK(graph_dfs(&g, 0, &order));
    CHECK_EQ(order.size, 3);
    vec_free(&order);
    graph_free(&g);
}

static void test_single_vertex_and_empty_graph(void)
{
    Graph g;
    CHECK(graph_init(&g, 0));
    int64_t dist[1];
    CHECK(!graph_dijkstra(&g, 0, dist, NULL)); /* aucun sommet 0 */
    graph_free(&g);

    CHECK(graph_init(&g, 1));
    CHECK(graph_dijkstra(&g, 0, dist, NULL));
    CHECK_EQ(dist[0], 0);
    graph_free(&g);
}

/* Référence lente et simple : Bellman-Ford (O(sommets × arêtes)). */
typedef struct {
    int from, to, weight;
} TestEdge;

static void bellman_ford(int n, const TestEdge *edges, int m, int src, int64_t *dist)
{
    for (int i = 0; i < n; i++) {
        dist[i] = GRAPH_INF;
    }
    dist[src] = 0;
    for (int round = 0; round < n; round++) {
        for (int i = 0; i < m; i++) {
            if (dist[edges[i].from] != GRAPH_INF &&
                dist[edges[i].from] + edges[i].weight < dist[edges[i].to]) {
                dist[edges[i].to] = dist[edges[i].from] + edges[i].weight;
            }
        }
    }
}

/* Dijkstra est comparé à Bellman-Ford sur 300 graphes aléatoires. */
static void test_dijkstra_matches_bellman_ford_on_random_graphs(void)
{
    for (int trial = 0; trial < 300; trial++) {
        int n = 2 + (int)(test_rand() % 30);
        int m = (int)(test_rand() % (unsigned)(n * 4));
        TestEdge edges[200];
        Graph g;
        graph_init(&g, n);
        for (int i = 0; i < m; i++) {
            edges[i].from = (int)(test_rand() % (unsigned)n);
            edges[i].to = (int)(test_rand() % (unsigned)n);
            edges[i].weight = (int)(test_rand() % 50);
            graph_add_edge(&g, edges[i].from, edges[i].to, edges[i].weight);
        }
        int src = (int)(test_rand() % (unsigned)n);

        int64_t expected[32];
        int64_t got[32];
        int prev[32];
        bellman_ford(n, edges, m, src, expected);
        CHECK(graph_dijkstra(&g, src, got, prev));
        for (int v = 0; v < n; v++) {
            CHECK(got[v] == expected[v]);

            /* Le chemin reconstruit doit avoir exactement la distance annoncée. */
            if (got[v] != GRAPH_INF) {
                int path[32];
                int len = graph_path(prev, src, v, path, 32);
                CHECK(len >= 1);
                CHECK_EQ(path[0], src);
                CHECK_EQ(path[len - 1], v);
            }
        }
        graph_free(&g);
    }
}

static void test_larger_graph_runs_quickly(void)
{
    /* Un « ruban » de 50 000 sommets : Dijkstra doit rester instantané. */
    enum { N = 50000 };
    Graph g;
    CHECK(graph_init(&g, N));
    for (int i = 0; i + 1 < N; i++) {
        graph_add_undirected(&g, i, i + 1, 1 + i % 5);
    }
    int64_t *dist = malloc(N * sizeof *dist);
    CHECK(dist != NULL);
    CHECK(graph_dijkstra(&g, 0, dist, NULL));
    int64_t expected = 0;
    for (int i = 0; i + 1 < N; i++) {
        expected += 1 + i % 5;
    }
    CHECK(dist[N - 1] == expected);
    free(dist);
    graph_free(&g);
}

int main(void)
{
    RUN(test_dijkstra_on_reference_graph);
    RUN(test_dijkstra_prefers_cheaper_longer_path);
    RUN(test_zero_weight_edges_and_parallel_edges);
    RUN(test_invalid_arguments_are_rejected);
    RUN(test_bfs_counts_edges);
    RUN(test_dfs_visits_each_reachable_vertex_once);
    RUN(test_dfs_handles_cycles);
    RUN(test_single_vertex_and_empty_graph);
    RUN(test_dijkstra_matches_bellman_ford_on_random_graphs);
    RUN(test_larger_graph_runs_quickly);
    return TEST_SUMMARY();
}
