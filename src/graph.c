#include "algos/graph.h"
#include "algos/heap.h"

#include <stdlib.h>

bool graph_init(Graph *g, int n)
{
    g->n = 0;
    g->adj = NULL;
    if (n < 0) {
        return false;
    }
    if (n > 0) {
        g->adj = calloc((size_t)n, sizeof *g->adj); /* calloc : tout à NULL */
        if (g->adj == NULL) {
            return false;
        }
    }
    g->n = n;
    return true;
}

void graph_free(Graph *g)
{
    for (int u = 0; u < g->n; u++) {
        Edge *e = g->adj[u];
        while (e != NULL) {
            Edge *next = e->next;
            free(e);
            e = next;
        }
    }
    free(g->adj);
    g->adj = NULL;
    g->n = 0;
}

bool graph_add_edge(Graph *g, int from, int to, int weight)
{
    if (from < 0 || from >= g->n || to < 0 || to >= g->n || weight < 0) {
        return false;
    }
    Edge *e = malloc(sizeof *e);
    if (e == NULL) {
        return false;
    }
    e->to = to;
    e->weight = weight;
    e->next = g->adj[from]; /* insertion en tête : O(1) */
    g->adj[from] = e;
    return true;
}

bool graph_add_undirected(Graph *g, int a, int b, int weight)
{
    if (!graph_add_edge(g, a, b, weight)) {
        return false;
    }
    if (!graph_add_edge(g, b, a, weight)) {
        /* Tout ou rien : on annule la première arête (elle est en tête). */
        Edge *e = g->adj[a];
        g->adj[a] = e->next;
        free(e);
        return false;
    }
    return true;
}

bool graph_bfs(const Graph *g, int src, int *dist, int *prev)
{
    if (src < 0 || src >= g->n || dist == NULL) {
        return false;
    }
    /* La file contient chaque sommet AU PLUS UNE fois : n cases suffisent. */
    int *queue = malloc((size_t)g->n * sizeof *queue);
    if (queue == NULL) {
        return false;
    }
    for (int i = 0; i < g->n; i++) {
        dist[i] = -1;
        if (prev != NULL) {
            prev[i] = -1;
        }
    }

    size_t head = 0;
    size_t tail = 0;
    queue[tail++] = src;
    dist[src] = 0;

    while (head < tail) {
        int u = queue[head++];
        for (const Edge *e = g->adj[u]; e != NULL; e = e->next) {
            if (dist[e->to] == -1) { /* jamais vu : on le découvre */
                dist[e->to] = dist[u] + 1;
                if (prev != NULL) {
                    prev[e->to] = u;
                }
                queue[tail++] = e->to;
            }
        }
    }
    free(queue);
    return true;
}

bool graph_dfs(const Graph *g, int src, Vec *order)
{
    if (src < 0 || src >= g->n || order == NULL) {
        return false;
    }
    bool *visited = calloc((size_t)g->n, sizeof *visited);
    if (visited == NULL) {
        return false;
    }

    /* DFS itératif : la pile des sommets à explorer est un Vec. */
    Vec stack;
    vec_init(&stack);
    bool ok = vec_push(&stack, src);

    while (ok && stack.size > 0) {
        int u;
        vec_pop(&stack, &u);
        if (visited[u]) {
            continue;
        }
        visited[u] = true;
        ok = vec_push(order, u);
        for (const Edge *e = g->adj[u]; ok && e != NULL; e = e->next) {
            if (!visited[e->to]) {
                ok = vec_push(&stack, e->to);
            }
        }
    }

    vec_free(&stack);
    free(visited);
    return ok;
}

bool graph_dijkstra(const Graph *g, int src, int64_t *dist, int *prev)
{
    if (src < 0 || src >= g->n || dist == NULL) {
        return false;
    }
    for (int i = 0; i < g->n; i++) {
        dist[i] = GRAPH_INF;
        if (prev != NULL) {
            prev[i] = -1;
        }
    }

    Heap heap;
    heap_init(&heap);
    dist[src] = 0;
    if (!heap_push(&heap, 0, src)) {
        return false;
    }

    HeapItem item;
    while (heap_pop(&heap, &item)) {
        int u = item.value;
        if (item.key > dist[u]) {
            continue; /* entrée périmée : on a déjà trouvé mieux depuis */
        }
        for (const Edge *e = g->adj[u]; e != NULL; e = e->next) {
            int64_t candidate = dist[u] + e->weight;
            if (candidate < dist[e->to]) {
                dist[e->to] = candidate;
                if (prev != NULL) {
                    prev[e->to] = u;
                }
                if (!heap_push(&heap, candidate, e->to)) {
                    heap_free(&heap);
                    return false;
                }
            }
        }
    }
    heap_free(&heap);
    return true;
}

int graph_path(const int *prev, int src, int dst, int *out, int cap)
{
    /* On remonte de dst vers src en suivant prev, puis on retourne le tout. */
    int len = 0;
    for (int v = dst; v != -1; v = prev[v]) {
        if (len >= cap) {
            return -1;
        }
        out[len++] = v;
        if (v == src) {
            break;
        }
    }
    if (len == 0 || out[len - 1] != src) {
        return -1; /* dst inatteignable depuis src */
    }
    for (int i = 0; i < len / 2; i++) {
        int tmp = out[i];
        out[i] = out[len - 1 - i];
        out[len - 1 - i] = tmp;
    }
    return len;
}
