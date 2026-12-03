#include "algos/sort.h"
#include "test.h"

#include <stdlib.h>
#include <string.h>

static int compare_ints(const void *x, const void *y)
{
    int a = *(const int *)x;
    int b = *(const int *)y;
    return (a > b) - (a < b);
}

typedef enum { RANDOM, SORTED, REVERSED, ALL_EQUAL, FEW_VALUES, SAWTOOTH } Shape;

static void fill(int *a, size_t n, Shape shape)
{
    for (size_t i = 0; i < n; i++) {
        switch (shape) {
        case RANDOM:    a[i] = (int)test_rand() % 100000 - 50000; break;
        case SORTED:    a[i] = (int)i; break;
        case REVERSED:  a[i] = (int)(n - i); break;
        case ALL_EQUAL: a[i] = 42; break;
        case FEW_VALUES: a[i] = (int)(test_rand() % 4); break;
        case SAWTOOTH:  a[i] = (int)(i % 50); break;
        }
    }
}

/* Vérifie un tri contre qsort (la référence de la bibliothèque standard). */
typedef void (*SortFn)(int *, size_t);

static void sort_merge_wrapper(int *a, size_t n)
{
    CHECK(sort_merge(a, n));
}

static void check_sort_against_qsort(SortFn sort)
{
    const size_t sizes[] = {0, 1, 2, 3, 15, 16, 17, 100, 1000, 20000};
    for (size_t s = 0; s < sizeof sizes / sizeof sizes[0]; s++) {
        for (int shape = RANDOM; shape <= SAWTOOTH; shape++) {
            size_t n = sizes[s];
            int *a = malloc((n + 1) * sizeof *a);
            int *expected = malloc((n + 1) * sizeof *expected);
            fill(a, n, (Shape)shape);
            memcpy(expected, a, n * sizeof *a);
            qsort(expected, n, sizeof *expected, compare_ints);

            sort(a, n);
            CHECK(sort_is_sorted(a, n));
            CHECK(memcmp(a, expected, n * sizeof *a) == 0);
            free(a);
            free(expected);
        }
    }
}

static void test_insertion_sort(void)
{
    /* O(n²) : on évite les très grands tableaux, qui seraient lents. */
    const size_t sizes[] = {0, 1, 2, 5, 50, 500};
    for (size_t s = 0; s < sizeof sizes / sizeof sizes[0]; s++) {
        for (int shape = RANDOM; shape <= SAWTOOTH; shape++) {
            size_t n = sizes[s];
            int *a = malloc((n + 1) * sizeof *a);
            int *expected = malloc((n + 1) * sizeof *expected);
            fill(a, n, (Shape)shape);
            memcpy(expected, a, n * sizeof *a);
            qsort(expected, n, sizeof *expected, compare_ints);
            sort_insertion(a, n);
            CHECK(memcmp(a, expected, n * sizeof *a) == 0);
            free(a);
            free(expected);
        }
    }
}

static void test_merge_sort(void)
{
    check_sort_against_qsort(sort_merge_wrapper);
}

static void test_quick_sort(void)
{
    check_sort_against_qsort(sort_quick);
}

static void test_quick_sort_on_large_adversarial_inputs(void)
{
    /* Des entrées qui font passer un tri rapide naïf en O(n²) : si ces cas
     * restent instantanés, le pivot et la partition en 3 zones font leur travail. */
    enum { N = 300000 };
    int *a = malloc(N * sizeof *a);
    const Shape shapes[] = {SORTED, REVERSED, ALL_EQUAL, SAWTOOTH};
    for (size_t s = 0; s < 4; s++) {
        fill(a, N, shapes[s]);
        sort_quick(a, N);
        CHECK(sort_is_sorted(a, N));
    }
    free(a);
}

static void test_is_sorted(void)
{
    int sorted[] = {1, 2, 2, 5};
    int unsorted[] = {1, 3, 2};
    CHECK(sort_is_sorted(sorted, 4));
    CHECK(!sort_is_sorted(unsorted, 3));
    CHECK(sort_is_sorted(unsorted, 0));
    CHECK(sort_is_sorted(unsorted, 1));
}

static void test_binary_search(void)
{
    int a[] = {1, 3, 3, 3, 7, 9, 12};
    size_t n = 7;
    size_t i = 99;

    CHECK(search_binary(a, n, 7, &i));
    CHECK_EQ(i, 4);
    CHECK(search_binary(a, n, 1, &i));
    CHECK_EQ(i, 0);
    CHECK(search_binary(a, n, 12, &i));
    CHECK_EQ(i, 6);
    CHECK(search_binary(a, n, 3, &i));
    CHECK_EQ(i, 1); /* 1re occurrence parmi les doublons */
    CHECK(search_binary(a, n, 9, NULL));

    CHECK(!search_binary(a, n, 0, &i));
    CHECK(!search_binary(a, n, 4, &i));
    CHECK(!search_binary(a, n, 100, &i));
    CHECK(!search_binary(a, 0, 1, &i)); /* tableau vide */
}

static void test_lower_bound(void)
{
    int a[] = {10, 20, 20, 30};
    CHECK_EQ(search_lower_bound(a, 4, 5), 0);
    CHECK_EQ(search_lower_bound(a, 4, 10), 0);
    CHECK_EQ(search_lower_bound(a, 4, 15), 1);
    CHECK_EQ(search_lower_bound(a, 4, 20), 1);
    CHECK_EQ(search_lower_bound(a, 4, 30), 3);
    CHECK_EQ(search_lower_bound(a, 4, 31), 4);
    CHECK_EQ(search_lower_bound(a, 0, 1), 0);
}

static void test_binary_search_finds_every_element(void)
{
    enum { N = 5000 };
    int *a = malloc(N * sizeof *a);
    for (int i = 0; i < N; i++) {
        a[i] = i * 3; /* multiples de 3 : les autres nombres sont absents */
    }
    for (int v = -2; v < N * 3 + 2; v++) {
        size_t idx = 0;
        bool found = search_binary(a, N, v, &idx);
        CHECK_EQ(found, v >= 0 && v % 3 == 0 && v / 3 < N);
        if (found) {
            CHECK_EQ(a[idx], v);
        }
    }
    free(a);
}

int main(void)
{
    RUN(test_insertion_sort);
    RUN(test_merge_sort);
    RUN(test_quick_sort);
    RUN(test_quick_sort_on_large_adversarial_inputs);
    RUN(test_is_sorted);
    RUN(test_binary_search);
    RUN(test_lower_bound);
    RUN(test_binary_search_finds_every_element);
    return TEST_SUMMARY();
}
