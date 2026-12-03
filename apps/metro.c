/*
 * metro : calcule un itinéraire dans un réseau de transport.
 *
 *   metro <reseau.txt> <départ> <arrivée> [--arrets]
 *
 * Par défaut, cherche l'itinéraire le plus RAPIDE (algorithme de Dijkstra).
 * Avec --arrets, cherche celui qui a le MOINS DE TRAJETS (parcours en largeur).
 *
 * Codes de retour : 0 itinéraire trouvé, 1 erreur (fichier, station inconnue,
 * arguments), 2 aucun itinéraire entre les deux stations.
 */

#include "algos/graph.h"
#include "algos/vec.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 512

/* ---------- table des noms de stations ---------- */
/* Chaque station reçoit un numéro (0, 1, 2…) : c'est son sommet dans le graphe.
 * La recherche est linéaire, O(n) : suffisant ici. L'exercice « hashmap »
 * permet de la remplacer par une table de hachage en O(1). */

typedef struct {
    char **names;
    size_t count;
    size_t capacity;
} NameTable;

static char *copy_string(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p != NULL) {
        memcpy(p, s, n);
    }
    return p;
}

static void names_free(NameTable *t)
{
    for (size_t i = 0; i < t->count; i++) {
        free(t->names[i]);
    }
    free(t->names);
    t->names = NULL;
    t->count = 0;
    t->capacity = 0;
}

static int names_find(const NameTable *t, const char *name)
{
    for (size_t i = 0; i < t->count; i++) {
        if (strcmp(t->names[i], name) == 0) {
            return (int)i;
        }
    }
    return -1;
}

/* Retourne le numéro de la station, en la créant si elle est nouvelle. -1 si échec. */
static int names_intern(NameTable *t, const char *name)
{
    int id = names_find(t, name);
    if (id >= 0) {
        return id;
    }
    if (t->count == t->capacity) {
        size_t new_capacity = t->capacity == 0 ? 16 : t->capacity * 2;
        char **bigger = realloc(t->names, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return -1;
        }
        t->names = bigger;
        t->capacity = new_capacity;
    }
    char *copy = copy_string(name);
    if (copy == NULL) {
        return -1;
    }
    t->names[t->count] = copy;
    return (int)t->count++;
}

/* ---------- lecture du fichier ---------- */

/* Retire les espaces (et le \n) au début et à la fin, sur place. */
static char *trim(char *s)
{
    while (isspace((unsigned char)*s)) {
        s++;
    }
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[--len] = '\0';
    }
    return s;
}

/* Lit le fichier. `links` reçoit les trajets sous forme de triplets (a, b, minutes). */
static bool load_network(const char *path, NameTable *names, Vec *links)
{
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        perror(path);
        return false;
    }

    char line[MAX_LINE];
    int line_number = 0;
    bool ok = true;

    while (ok && fgets(line, sizeof line, f) != NULL) {
        line_number++;
        if (strchr(line, '\n') == NULL && !feof(f)) {
            fprintf(stderr, "%s:%d : ligne trop longue\n", path, line_number);
            ok = false;
            break;
        }

        char *text = trim(line);
        if (text[0] == '\0' || text[0] == '#') {
            continue;
        }

        char *first = strchr(text, ';');
        char *second = first != NULL ? strchr(first + 1, ';') : NULL;
        if (second == NULL) {
            fprintf(stderr, "%s:%d : format attendu « stationA;stationB;minutes »\n", path, line_number);
            ok = false;
            break;
        }
        *first = '\0';
        *second = '\0';
        char *a = trim(text);
        char *b = trim(first + 1);
        char *minutes_text = trim(second + 1);

        char *end = NULL;
        long minutes = strtol(minutes_text, &end, 10);
        if (a[0] == '\0' || b[0] == '\0' || minutes_text[0] == '\0' || *end != '\0' ||
            minutes < 0 || minutes > 100000) {
            fprintf(stderr, "%s:%d : station vide ou durée invalide (entier de 0 à 100000)\n",
                    path, line_number);
            ok = false;
            break;
        }

        int ia = names_intern(names, a);
        int ib = names_intern(names, b);
        if (ia < 0 || ib < 0 || !vec_push(links, ia) || !vec_push(links, ib) ||
            !vec_push(links, (int)minutes)) {
            fprintf(stderr, "mémoire insuffisante\n");
            ok = false;
        }
    }

    fclose(f);
    return ok;
}

/* ---------- affichage ---------- */

/* Durée de la plus courte arête u -> v (il peut y en avoir plusieurs). */
static int edge_minutes(const Graph *g, int u, int v)
{
    int best = -1;
    for (const Edge *e = g->adj[u]; e != NULL; e = e->next) {
        if (e->to == v && (best < 0 || e->weight < best)) {
            best = e->weight;
        }
    }
    return best;
}

static void print_usage(const char *program)
{
    fprintf(stderr, "Usage : %s <reseau.txt> <départ> <arrivée> [--arrets]\n", program);
}

int main(int argc, char **argv)
{
    bool fewest_stops = false;
    const char *positional[3];
    int positional_count = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--arrets") == 0) {
            fewest_stops = true;
        } else if (positional_count < 3) {
            positional[positional_count++] = argv[i];
        } else {
            positional_count = 4; /* trop d'arguments */
        }
    }
    if (positional_count != 3) {
        print_usage(argv[0]);
        return 1;
    }

    NameTable names = {0};
    Vec links;
    vec_init(&links);
    Graph graph = {0};
    int *prev = NULL;
    int *hops = NULL;
    int64_t *dist = NULL;
    int *path = NULL;
    int status = 1;

    if (!load_network(positional[0], &names, &links)) {
        goto cleanup;
    }
    if (names.count == 0) {
        fprintf(stderr, "%s : le réseau est vide\n", positional[0]);
        goto cleanup;
    }

    int from = names_find(&names, positional[1]);
    int to = names_find(&names, positional[2]);
    if (from < 0 || to < 0) {
        fprintf(stderr, "Station inconnue : %s\nStations disponibles :", from < 0 ? positional[1] : positional[2]);
        for (size_t i = 0; i < names.count; i++) {
            fprintf(stderr, " %s%s", names.names[i], i + 1 < names.count ? "," : "\n");
        }
        goto cleanup;
    }

    int n = (int)names.count;
    if (!graph_init(&graph, n)) {
        fprintf(stderr, "mémoire insuffisante\n");
        goto cleanup;
    }
    for (size_t i = 0; i + 2 < links.size; i += 3) {
        if (!graph_add_undirected(&graph, links.data[i], links.data[i + 1], links.data[i + 2])) {
            fprintf(stderr, "mémoire insuffisante\n");
            goto cleanup;
        }
    }

    prev = malloc((size_t)n * sizeof *prev);
    hops = malloc((size_t)n * sizeof *hops);
    dist = malloc((size_t)n * sizeof *dist);
    path = malloc((size_t)n * sizeof *path);
    if (prev == NULL || hops == NULL || dist == NULL || path == NULL) {
        fprintf(stderr, "mémoire insuffisante\n");
        goto cleanup;
    }

    bool computed = fewest_stops ? graph_bfs(&graph, from, hops, prev)
                                 : graph_dijkstra(&graph, from, dist, prev);
    if (!computed) {
        fprintf(stderr, "calcul impossible\n");
        goto cleanup;
    }

    int length = graph_path(prev, from, to, path, n);
    if (length < 0) {
        printf("Aucun itinéraire entre %s et %s.\n", positional[1], positional[2]);
        status = 2;
        goto cleanup;
    }

    printf("Itinéraire de %s à %s (%s)\n", names.names[from], names.names[to],
           fewest_stops ? "le moins de trajets" : "le plus rapide");
    int elapsed = 0;
    for (int i = 0; i < length; i++) {
        if (i > 0) {
            elapsed += edge_minutes(&graph, path[i - 1], path[i]);
        }
        printf("  %3d min  %s\n", elapsed, names.names[path[i]]);
    }
    printf("Total : %d min, %d trajets\n", elapsed, length - 1);
    status = 0;

cleanup:
    free(path);
    free(dist);
    free(hops);
    free(prev);
    graph_free(&graph);
    vec_free(&links);
    names_free(&names);
    return status;
}
