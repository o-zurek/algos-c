#include "algos/vec.h"
#include "test.h"

static void test_push_and_get(void)
{
    Vec v;
    vec_init(&v);
    for (int i = 0; i < 1000; i++) {
        CHECK(vec_push(&v, i * 2));
    }
    CHECK_EQ(v.size, 1000);
    CHECK(v.capacity >= 1000);

    int x = -1;
    CHECK(vec_get(&v, 0, &x));
    CHECK_EQ(x, 0);
    CHECK(vec_get(&v, 999, &x));
    CHECK_EQ(x, 1998);
    vec_free(&v);
}

static void test_out_of_range_is_rejected(void)
{
    Vec v;
    vec_init(&v);
    int x = 42;
    CHECK(!vec_get(&v, 0, &x)); /* vide */
    CHECK_EQ(x, 42);            /* *out n'est pas touché */
    vec_push(&v, 1);
    CHECK(!vec_get(&v, 1, &x));
    CHECK(!vec_set(&v, 1, 5));
    CHECK(vec_set(&v, 0, 5));
    CHECK(vec_get(&v, 0, &x));
    CHECK_EQ(x, 5);
    vec_free(&v);
}

static void test_pop(void)
{
    Vec v;
    vec_init(&v);
    int x;
    CHECK(!vec_pop(&v, &x));
    vec_push(&v, 10);
    vec_push(&v, 20);
    CHECK(vec_pop(&v, &x));
    CHECK_EQ(x, 20);
    CHECK(vec_pop(&v, NULL)); /* out peut être NULL */
    CHECK_EQ(v.size, 0);
    CHECK(!vec_pop(&v, &x));
    vec_free(&v);
}

static void test_clear_keeps_capacity_and_free_allows_reuse(void)
{
    Vec v;
    vec_init(&v);
    for (int i = 0; i < 100; i++) {
        vec_push(&v, i);
    }
    size_t cap = v.capacity;
    vec_clear(&v);
    CHECK_EQ(v.size, 0);
    CHECK_EQ(v.capacity, cap);

    vec_free(&v);
    CHECK(v.data == NULL);
    CHECK_EQ(v.capacity, 0);
    CHECK(vec_push(&v, 7)); /* réutilisable après free */
    vec_free(&v);
    vec_free(&v); /* double free du Vec : sans danger */
}

int main(void)
{
    RUN(test_push_and_get);
    RUN(test_out_of_range_is_rejected);
    RUN(test_pop);
    RUN(test_clear_keeps_capacity_and_free_allows_reuse);
    return TEST_SUMMARY();
}
