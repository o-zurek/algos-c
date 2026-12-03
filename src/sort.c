#include "algos/sort.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void sort_insertion(int *a, size_t n)
{
    /* À chaque tour, a[0..i) est déjà trié : on glisse a[i] à sa place,
     * comme on range des cartes dans sa main. */
    for (size_t i = 1; i < n; i++) {
        int key = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > key) {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = key;
    }
}

/* ---------- tri fusion ---------- */

static void merge_sort_rec(int *a, int *tmp, size_t n)
{
    if (n < 2) {
        return;
    }
    size_t mid = n / 2;
    merge_sort_rec(a, tmp, mid);
    merge_sort_rec(a + mid, tmp, n - mid);

    /* Fusion de deux moitiés triées. `<=` garde l'ordre des égaux (stabilité). */
    size_t i = 0;
    size_t j = mid;
    size_t k = 0;
    while (i < mid && j < n) {
        tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    }
    while (i < mid) {
        tmp[k++] = a[i++];
    }
    while (j < n) {
        tmp[k++] = a[j++];
    }
    memcpy(a, tmp, n * sizeof *a);
}

bool sort_merge(int *a, size_t n)
{
    if (n < 2) {
        return true;
    }
    if (n > SIZE_MAX / sizeof *a) {
        return false;
    }
    int *tmp = malloc(n * sizeof *tmp);
    if (tmp == NULL) {
        return false;
    }
    merge_sort_rec(a, tmp, n);
    free(tmp);
    return true;
}

/* ---------- tri rapide ---------- */

static void swap_ints(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

static int median_of_three(int x, int y, int z)
{
    if (x < y) {
        if (y < z) {
            return y;
        }
        return x < z ? z : x;
    }
    if (x < z) {
        return x;
    }
    return y < z ? z : y;
}

static void quick_rec(int *a, size_t n)
{
    while (n > 16) {
        int pivot = median_of_three(a[0], a[n / 2], a[n - 1]);

        /* Partition en 3 zones (drapeau hollandais) :
         *   [0, lt)   < pivot
         *   [lt, i)   = pivot
         *   [i, gt)   pas encore examinés
         *   [gt, n)   > pivot
         * Avec 3 zones, un tableau plein de doublons reste rapide. */
        size_t lt = 0;
        size_t i = 0;
        size_t gt = n;
        while (i < gt) {
            if (a[i] < pivot) {
                swap_ints(&a[lt], &a[i]);
                lt++;
                i++;
            } else if (a[i] > pivot) {
                gt--;
                swap_ints(&a[i], &a[gt]);
            } else {
                i++;
            }
        }

        /* On récurse sur la PLUS PETITE partie et on boucle sur l'autre :
         * la profondeur de pile reste en O(log n), même dans un mauvais cas. */
        size_t left_n = lt;
        size_t right_n = n - gt;
        if (left_n < right_n) {
            quick_rec(a, left_n);
            a += gt;
            n = right_n;
        } else {
            quick_rec(a + gt, right_n);
            n = left_n;
        }
    }
    sort_insertion(a, n); /* pour les petits morceaux, l'insertion est plus rapide */
}

void sort_quick(int *a, size_t n)
{
    quick_rec(a, n);
}

/* ---------- vérification et recherche ---------- */

bool sort_is_sorted(const int *a, size_t n)
{
    for (size_t i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return false;
        }
    }
    return true;
}

size_t search_lower_bound(const int *a, size_t n, int target)
{
    /* Intervalle [lo, hi) : on le coupe en deux à chaque tour.
     * mid = lo + (hi - lo) / 2 évite le dépassement de (lo + hi). */
    size_t lo = 0;
    size_t hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] < target) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

bool search_binary(const int *a, size_t n, int target, size_t *index)
{
    size_t i = search_lower_bound(a, n, target);
    if (i < n && a[i] == target) {
        if (index != NULL) {
            *index = i;
        }
        return true;
    }
    return false;
}
