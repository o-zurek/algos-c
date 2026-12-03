#include "algos/heap.h"

#include <stdlib.h>

void heap_init(Heap *h)
{
    h->items = NULL;
    h->size = 0;
    h->capacity = 0;
}

void heap_free(Heap *h)
{
    free(h->items);
    heap_init(h);
}

static void swap_items(HeapItem *a, HeapItem *b)
{
    HeapItem tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Fait « remonter » l'élément i tant qu'il est plus petit que son parent. */
static void sift_up(Heap *h, size_t i)
{
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (h->items[parent].key <= h->items[i].key) {
            break;
        }
        swap_items(&h->items[parent], &h->items[i]);
        i = parent;
    }
}

/* Fait « descendre » l'élément i tant qu'un de ses enfants est plus petit. */
static void sift_down(Heap *h, size_t i)
{
    for (;;) {
        size_t left = 2 * i + 1;
        size_t right = left + 1;
        size_t smallest = i;

        if (left < h->size && h->items[left].key < h->items[smallest].key) {
            smallest = left;
        }
        if (right < h->size && h->items[right].key < h->items[smallest].key) {
            smallest = right;
        }
        if (smallest == i) {
            break;
        }
        swap_items(&h->items[i], &h->items[smallest]);
        i = smallest;
    }
}

bool heap_push(Heap *h, int64_t key, int value)
{
    if (h->size == h->capacity) {
        size_t new_capacity;
        if (h->capacity == 0) {
            new_capacity = 16;
        } else if (h->capacity > SIZE_MAX / sizeof(HeapItem) / 2) {
            return false;
        } else {
            new_capacity = h->capacity * 2;
        }
        HeapItem *bigger = realloc(h->items, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        h->items = bigger;
        h->capacity = new_capacity;
    }

    h->items[h->size].key = key;
    h->items[h->size].value = value;
    sift_up(h, h->size);
    h->size++;
    return true;
}

bool heap_pop(Heap *h, HeapItem *out)
{
    if (h->size == 0) {
        return false;
    }
    if (out != NULL) {
        *out = h->items[0];
    }
    /* Le dernier élément prend la place de la racine, puis on le fait descendre. */
    h->size--;
    if (h->size > 0) {
        h->items[0] = h->items[h->size];
        sift_down(h, 0);
    }
    return true;
}

bool heap_peek(const Heap *h, HeapItem *out)
{
    if (h->size == 0) {
        return false;
    }
    *out = h->items[0];
    return true;
}
