#include "algos/heap.h"
#include "test.h"

static void test_pop_returns_sorted_order(void)
{
    Heap h;
    heap_init(&h);
    int64_t keys[] = {5, 3, 8, 1, 9, 2, 7};
    for (int i = 0; i < 7; i++) {
        CHECK(heap_push(&h, keys[i], i));
    }
    int64_t expected[] = {1, 2, 3, 5, 7, 8, 9};
    for (int i = 0; i < 7; i++) {
        HeapItem item;
        CHECK(heap_pop(&h, &item));
        CHECK_EQ(item.key, expected[i]);
    }
    CHECK_EQ(h.size, 0);
    heap_free(&h);
}

static void test_value_follows_its_key(void)
{
    Heap h;
    heap_init(&h);
    heap_push(&h, 30, 300);
    heap_push(&h, 10, 100);
    heap_push(&h, 20, 200);
    HeapItem item;
    heap_pop(&h, &item);
    CHECK_EQ(item.value, 100);
    heap_pop(&h, &item);
    CHECK_EQ(item.value, 200);
    heap_pop(&h, &item);
    CHECK_EQ(item.value, 300);
    heap_free(&h);
}

static void test_empty_heap(void)
{
    Heap h;
    heap_init(&h);
    HeapItem item;
    CHECK(!heap_pop(&h, &item));
    CHECK(!heap_peek(&h, &item));
    heap_free(&h);
}

static void test_peek_does_not_remove(void)
{
    Heap h;
    heap_init(&h);
    heap_push(&h, 4, 0);
    heap_push(&h, 2, 0);
    HeapItem item;
    CHECK(heap_peek(&h, &item));
    CHECK_EQ(item.key, 2);
    CHECK_EQ(h.size, 2);
    heap_free(&h);
}

static void test_duplicates_and_negative_keys(void)
{
    Heap h;
    heap_init(&h);
    int64_t keys[] = {3, -5, 3, 0, -5, 3};
    for (int i = 0; i < 6; i++) {
        heap_push(&h, keys[i], i);
    }
    int64_t expected[] = {-5, -5, 0, 3, 3, 3};
    for (int i = 0; i < 6; i++) {
        HeapItem item;
        CHECK(heap_pop(&h, &item));
        CHECK_EQ(item.key, expected[i]);
    }
    heap_free(&h);
}

static void test_many_random_keys_come_out_sorted(void)
{
    Heap h;
    heap_init(&h);
    for (int i = 0; i < 20000; i++) {
        CHECK(heap_push(&h, (int64_t)(test_rand() % 1000), i));
    }
    int64_t previous = -1;
    int count = 0;
    HeapItem item;
    while (heap_pop(&h, &item)) {
        CHECK(item.key >= previous);
        previous = item.key;
        count++;
    }
    CHECK_EQ(count, 20000);
    heap_free(&h);
}

static void test_interleaved_push_and_pop(void)
{
    Heap h;
    heap_init(&h);
    heap_push(&h, 10, 0);
    heap_push(&h, 5, 0);
    HeapItem item;
    heap_pop(&h, &item);
    CHECK_EQ(item.key, 5);
    heap_push(&h, 1, 0);
    heap_push(&h, 7, 0);
    heap_pop(&h, &item);
    CHECK_EQ(item.key, 1);
    heap_pop(&h, &item);
    CHECK_EQ(item.key, 7);
    heap_pop(&h, &item);
    CHECK_EQ(item.key, 10);
    CHECK(!heap_pop(&h, &item));
    heap_free(&h);
}

int main(void)
{
    RUN(test_pop_returns_sorted_order);
    RUN(test_value_follows_its_key);
    RUN(test_empty_heap);
    RUN(test_peek_does_not_remove);
    RUN(test_duplicates_and_negative_keys);
    RUN(test_many_random_keys_come_out_sorted);
    RUN(test_interleaved_push_and_pop);
    return TEST_SUMMARY();
}
