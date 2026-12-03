#ifndef ALGOS_SORT_H
#define ALGOS_SORT_H

/*
 * Tris et recherche dichotomique sur des tableaux d'entiers.
 *
 *   tri            pire cas      moyenne      mémoire   stable
 *   insertion      O(n²)         O(n²)        O(1)      oui
 *   fusion         O(n log n)    O(n log n)   O(n)      oui
 *   rapide         O(n²)*        O(n log n)   O(log n)  non
 *   (*) très improbable ici : pivot médian de 3 + partition en 3 zones.
 */

#include <stdbool.h>
#include <stddef.h>

void sort_insertion(int *a, size_t n);
bool sort_merge(int *a, size_t n);   /* false si la mémoire auxiliaire manque */
void sort_quick(int *a, size_t n);

bool sort_is_sorted(const int *a, size_t n);

/* Premier indice i tel que a[i] >= target (n si aucun). Tableau TRIÉ requis. */
size_t search_lower_bound(const int *a, size_t n, int target);

/* Recherche dichotomique en O(log n). Tableau TRIÉ requis.
 * Si target est présent, écrit l'indice de sa 1re occurrence dans *index. */
bool search_binary(const int *a, size_t n, int target, size_t *index);

#endif
