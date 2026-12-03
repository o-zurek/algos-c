#ifndef ALGOS_HEAP_H
#define ALGOS_HEAP_H

/*
 * Tas binaire « min » (file de priorité).
 *
 * C'est un arbre binaire COMPLET rangé dans un simple tableau :
 *   - le parent de l'indice i est (i - 1) / 2
 *   - les enfants de i sont 2i + 1 et 2i + 2
 * Invariant : la clé d'un parent est toujours <= celle de ses enfants.
 * Donc le plus petit élément est toujours en position 0.
 *
 * push et pop coûtent O(log n), la lecture du minimum O(1).
 * Le tas est l'ingrédient qui rend l'algorithme de Dijkstra efficace.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    int64_t key;  /* la priorité (plus petit = plus prioritaire) */
    int value;    /* la donnée associée (par ex. un numéro de sommet) */
} HeapItem;

typedef struct {
    HeapItem *items;
    size_t size;
    size_t capacity;
} Heap;

void heap_init(Heap *h);
void heap_free(Heap *h);
bool heap_push(Heap *h, int64_t key, int value);
bool heap_pop(Heap *h, HeapItem *out);        /* retire le minimum */
bool heap_peek(const Heap *h, HeapItem *out); /* lit le minimum sans le retirer */

#endif
