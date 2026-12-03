#include "algos/list.h"
#include "test.h"

/* Copie le contenu de la liste dans un tableau pour le comparer facilement. */
static size_t to_array(const List *l, int *out, size_t cap)
{
    size_t n = 0;
    for (const ListNode *node = l->head; node != NULL && n < cap; node = node->next) {
        out[n++] = node->value;
    }
    return n;
}

static void check_list(const List *l, const int *expected, size_t n)
{
    int got[64];
    size_t len = to_array(l, got, 64);
    CHECK_EQ(l->size, n);
    CHECK_EQ(len, n);
    for (size_t i = 0; i < n && i < len; i++) {
        CHECK_EQ(got[i], expected[i]);
    }
    if (n == 0) {
        CHECK(l->head == NULL);
        CHECK(l->tail == NULL);
    } else {
        CHECK(l->tail != NULL && l->tail->next == NULL);
        CHECK_EQ(l->tail->value, expected[n - 1]);
    }
}

static void test_push_front_and_back(void)
{
    List l;
    list_init(&l);
    check_list(&l, NULL, 0);

    list_push_back(&l, 2);
    list_push_back(&l, 3);
    list_push_front(&l, 1);
    list_push_front(&l, 0);
    int expected[] = {0, 1, 2, 3};
    check_list(&l, expected, 4);
    list_free(&l);
}

static void test_pop_front_until_empty(void)
{
    List l;
    list_init(&l);
    for (int i = 1; i <= 3; i++) {
        list_push_back(&l, i);
    }
    int x;
    CHECK(list_pop_front(&l, &x));
    CHECK_EQ(x, 1);
    CHECK(list_pop_front(&l, NULL));
    CHECK(list_pop_front(&l, &x));
    CHECK_EQ(x, 3);
    check_list(&l, NULL, 0); /* head ET tail doivent être NULL */
    CHECK(!list_pop_front(&l, &x));

    /* Après avoir tout retiré, la liste doit rester utilisable. */
    list_push_back(&l, 9);
    int expected[] = {9};
    check_list(&l, expected, 1);
    list_free(&l);
}

static void test_remove_head_middle_tail(void)
{
    List l;
    list_init(&l);
    for (int i = 1; i <= 5; i++) {
        list_push_back(&l, i);
    }

    CHECK(list_remove(&l, 3)); /* milieu */
    int a[] = {1, 2, 4, 5};
    check_list(&l, a, 4);

    CHECK(list_remove(&l, 1)); /* tête */
    int b[] = {2, 4, 5};
    check_list(&l, b, 3);

    CHECK(list_remove(&l, 5)); /* queue : tail doit reculer */
    int c[] = {2, 4};
    check_list(&l, c, 2);

    list_push_back(&l, 6); /* ... sinon cet ajout se ferait au mauvais endroit */
    int d[] = {2, 4, 6};
    check_list(&l, d, 3);

    CHECK(!list_remove(&l, 99));
    check_list(&l, d, 3);
    list_free(&l);
}

static void test_remove_only_first_occurrence(void)
{
    List l;
    list_init(&l);
    int values[] = {7, 1, 7, 7};
    for (size_t i = 0; i < 4; i++) {
        list_push_back(&l, values[i]);
    }
    CHECK(list_remove(&l, 7));
    int expected[] = {1, 7, 7};
    check_list(&l, expected, 3);
    list_free(&l);
}

static void test_contains(void)
{
    List l;
    list_init(&l);
    CHECK(!list_contains(&l, 1));
    list_push_back(&l, 1);
    list_push_back(&l, 2);
    CHECK(list_contains(&l, 2));
    CHECK(!list_contains(&l, 3));
    list_free(&l);
}

static void test_reverse(void)
{
    List l;
    list_init(&l);
    list_reverse(&l); /* liste vide : ne doit pas planter */
    check_list(&l, NULL, 0);

    list_push_back(&l, 1);
    list_reverse(&l); /* un seul élément */
    int one[] = {1};
    check_list(&l, one, 1);

    list_push_back(&l, 2);
    list_push_back(&l, 3);
    list_reverse(&l);
    int rev[] = {3, 2, 1};
    check_list(&l, rev, 3);

    list_push_back(&l, 0); /* tail doit pointer sur l'ancien premier */
    int more[] = {3, 2, 1, 0};
    check_list(&l, more, 4);
    list_free(&l);
}

static void test_free_resets_the_list(void)
{
    List l;
    list_init(&l);
    list_push_back(&l, 1);
    list_free(&l);
    check_list(&l, NULL, 0);
    list_free(&l); /* double free : sans danger */
}

int main(void)
{
    RUN(test_push_front_and_back);
    RUN(test_pop_front_until_empty);
    RUN(test_remove_head_middle_tail);
    RUN(test_remove_only_first_occurrence);
    RUN(test_contains);
    RUN(test_reverse);
    RUN(test_free_resets_the_list);
    return TEST_SUMMARY();
}
