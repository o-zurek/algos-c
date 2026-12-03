#include "queue.h"
#include "test.h"

static void test_new_queue_is_empty(void)
{
    Queue q;
    queue_init(&q);
    CHECK(queue_is_empty(&q));
    CHECK_EQ(q.size, 0);
    int x;
    CHECK(!queue_dequeue(&q, &x));
    CHECK(!queue_peek(&q, &x));
    queue_free(&q);
}

static void test_first_in_first_out(void)
{
    Queue q;
    queue_init(&q);
    for (int i = 1; i <= 5; i++) {
        CHECK(queue_enqueue(&q, i * 10));
    }
    CHECK_EQ(q.size, 5);
    CHECK(!queue_is_empty(&q));
    for (int i = 1; i <= 5; i++) {
        int x = -1;
        CHECK(queue_dequeue(&q, &x));
        CHECK_EQ(x, i * 10); /* l'ordre d'arrivée est respecté */
    }
    CHECK(queue_is_empty(&q));
    queue_free(&q);
}

static void test_peek_does_not_remove(void)
{
    Queue q;
    queue_init(&q);
    queue_enqueue(&q, 7);
    queue_enqueue(&q, 8);
    int x = 0;
    CHECK(queue_peek(&q, &x));
    CHECK_EQ(x, 7);
    CHECK(queue_peek(&q, &x));
    CHECK_EQ(x, 7);
    CHECK_EQ(q.size, 2);
    queue_free(&q);
}

static void test_dequeue_on_empty_leaves_out_untouched(void)
{
    Queue q;
    queue_init(&q);
    int x = 1234;
    CHECK(!queue_dequeue(&q, &x));
    CHECK_EQ(x, 1234);
    queue_free(&q);
}

static void test_dequeue_accepts_null_out(void)
{
    Queue q;
    queue_init(&q);
    queue_enqueue(&q, 1);
    queue_enqueue(&q, 2);
    CHECK(queue_dequeue(&q, NULL));
    int x = 0;
    CHECK(queue_dequeue(&q, &x));
    CHECK_EQ(x, 2);
    queue_free(&q);
}

/* Le piège classique : après avoir vidé la file, tail doit être remis à NULL.
 * Sinon le prochain enqueue écrit dans un maillon déjà libéré. */
static void test_queue_is_reusable_after_becoming_empty(void)
{
    Queue q;
    queue_init(&q);
    queue_enqueue(&q, 1);
    int x;
    CHECK(queue_dequeue(&q, &x));
    CHECK(q.head == NULL);
    CHECK(q.tail == NULL);

    CHECK(queue_enqueue(&q, 2));
    CHECK(queue_enqueue(&q, 3));
    CHECK(queue_dequeue(&q, &x));
    CHECK_EQ(x, 2);
    CHECK(queue_dequeue(&q, &x));
    CHECK_EQ(x, 3);
    CHECK(queue_is_empty(&q));
    queue_free(&q);
}

static void test_interleaved_operations(void)
{
    Queue q;
    queue_init(&q);
    int x;
    queue_enqueue(&q, 1);
    queue_enqueue(&q, 2);
    queue_dequeue(&q, &x);
    CHECK_EQ(x, 1);
    queue_enqueue(&q, 3);
    queue_dequeue(&q, &x);
    CHECK_EQ(x, 2);
    queue_enqueue(&q, 4);
    queue_dequeue(&q, &x);
    CHECK_EQ(x, 3);
    queue_dequeue(&q, &x);
    CHECK_EQ(x, 4);
    CHECK(queue_is_empty(&q));
    queue_free(&q);
}

static void test_many_elements(void)
{
    Queue q;
    queue_init(&q);
    for (int i = 0; i < 100000; i++) {
        CHECK(queue_enqueue(&q, i));
    }
    for (int i = 0; i < 100000; i++) {
        int x = -1;
        CHECK(queue_dequeue(&q, &x));
        CHECK_EQ(x, i);
    }
    CHECK(queue_is_empty(&q));
    queue_free(&q);
}

/* Si queue_free oublie un maillon, l'outil de détection de fuites (ASan) le
 * signale à la fin du programme : il suffit de ne pas tout retirer ici. */
static void test_free_releases_remaining_elements(void)
{
    Queue q;
    queue_init(&q);
    for (int i = 0; i < 50; i++) {
        queue_enqueue(&q, i);
    }
    queue_free(&q);
    CHECK(q.head == NULL);
    CHECK(q.tail == NULL);
    CHECK_EQ(q.size, 0);

    CHECK(queue_enqueue(&q, 1)); /* réutilisable après free */
    queue_free(&q);
}

int main(void)
{
    RUN(test_new_queue_is_empty);
    RUN(test_first_in_first_out);
    RUN(test_peek_does_not_remove);
    RUN(test_dequeue_on_empty_leaves_out_untouched);
    RUN(test_dequeue_accepts_null_out);
    RUN(test_queue_is_reusable_after_becoming_empty);
    RUN(test_interleaved_operations);
    RUN(test_many_elements);
    RUN(test_free_releases_remaining_elements);
    return TEST_SUMMARY();
}
