#include "algos/bst.h"
#include "test.h"

/* Vérifie que le parcours infixe donne exactement `expected`, dans l'ordre. */
static void check_keys(const Bst *t, const int *expected, size_t n)
{
    Vec v;
    vec_init(&v);
    CHECK(bst_inorder(t, &v));
    CHECK_EQ(v.size, n);
    for (size_t i = 0; i < n && i < v.size; i++) {
        CHECK_EQ(v.data[i], expected[i]);
    }
    CHECK_EQ(t->size, n);
    vec_free(&v);
}

static Bst sample_tree(void)
{
    /*        50
     *       /  \
     *     30    70
     *    / \   /  \
     *  20  40 60  80      */
    Bst t;
    bst_init(&t);
    int keys[] = {50, 30, 70, 20, 40, 60, 80};
    for (size_t i = 0; i < 7; i++) {
        bst_insert(&t, keys[i]);
    }
    return t;
}

static void test_insert_and_contains(void)
{
    Bst t = sample_tree();
    int sorted[] = {20, 30, 40, 50, 60, 70, 80};
    check_keys(&t, sorted, 7);
    CHECK(bst_contains(&t, 60));
    CHECK(bst_contains(&t, 20));
    CHECK(!bst_contains(&t, 65));
    CHECK(!bst_contains(&t, 0));
    bst_free(&t);
}

static void test_duplicates_are_refused(void)
{
    Bst t = sample_tree();
    CHECK_EQ(bst_insert(&t, 40), BST_DUPLICATE);
    CHECK_EQ(bst_insert(&t, 41), BST_OK);
    CHECK_EQ(t.size, 8);
    bst_free(&t);
}

static void test_min_max_and_empty_tree(void)
{
    Bst t;
    bst_init(&t);
    int x;
    CHECK(!bst_min(&t, &x));
    CHECK(!bst_max(&t, &x));
    CHECK_EQ(bst_height(&t), 0);
    CHECK(!bst_contains(&t, 1));
    CHECK(!bst_remove(&t, 1));

    t = sample_tree();
    CHECK(bst_min(&t, &x));
    CHECK_EQ(x, 20);
    CHECK(bst_max(&t, &x));
    CHECK_EQ(x, 80);
    bst_free(&t);
}

static void test_height(void)
{
    Bst t = sample_tree();
    CHECK_EQ(bst_height(&t), 3); /* arbre équilibré : log2(7) */
    bst_free(&t);

    /* Insertion dans l'ordre : l'arbre dégénère en liste (hauteur = n). */
    bst_init(&t);
    for (int i = 1; i <= 500; i++) {
        bst_insert(&t, i);
    }
    CHECK_EQ(bst_height(&t), 500);
    bst_free(&t); /* la libération ne doit pas déborder la pile */
}

static void test_remove_leaf(void)
{
    Bst t = sample_tree();
    CHECK(bst_remove(&t, 20));
    int expected[] = {30, 40, 50, 60, 70, 80};
    check_keys(&t, expected, 6);
    bst_free(&t);
}

static void test_remove_node_with_one_child(void)
{
    Bst t = sample_tree();
    bst_remove(&t, 20);
    CHECK(bst_remove(&t, 30)); /* 30 n'a plus que le fils 40 */
    int expected[] = {40, 50, 60, 70, 80};
    check_keys(&t, expected, 5);
    CHECK(bst_contains(&t, 40));
    bst_free(&t);
}

static void test_remove_node_with_two_children(void)
{
    Bst t = sample_tree();
    CHECK(bst_remove(&t, 70)); /* successeur direct : 80 est le seul à droite de 70... */
    int a[] = {20, 30, 40, 50, 60, 80};
    check_keys(&t, a, 6);

    CHECK(bst_remove(&t, 50)); /* la racine, avec deux fils */
    int b[] = {20, 30, 40, 60, 80};
    check_keys(&t, b, 5);
    bst_free(&t);
}

static void test_remove_when_successor_is_deep(void)
{
    /*      10
     *        \
     *         50
     *        /  \
     *      30    90
     *     /
     *   20           successeur de 10 = 20 (le plus à gauche à droite de 10) */
    Bst t;
    bst_init(&t);
    int keys[] = {10, 50, 30, 90, 20};
    for (size_t i = 0; i < 5; i++) {
        bst_insert(&t, keys[i]);
    }
    CHECK(bst_remove(&t, 10));
    int a[] = {20, 30, 50, 90};
    check_keys(&t, a, 4);

    CHECK(bst_remove(&t, 50)); /* 2 fils : 30 et 90, successeur 90 */
    int b[] = {20, 30, 90};
    check_keys(&t, b, 3);
    bst_free(&t);
}

static void test_remove_missing_key(void)
{
    Bst t = sample_tree();
    CHECK(!bst_remove(&t, 55));
    CHECK_EQ(t.size, 7);
    bst_free(&t);
}

static void test_remove_everything(void)
{
    Bst t = sample_tree();
    int order[] = {50, 20, 80, 30, 70, 40, 60};
    for (size_t i = 0; i < 7; i++) {
        CHECK(bst_remove(&t, order[i]));
    }
    CHECK_EQ(t.size, 0);
    CHECK(t.root == NULL);
    bst_free(&t);
}

/* Test « par modèle » : on applique des milliers d'opérations aléatoires à
 * l'arbre ET à un simple tableau de booléens, puis on compare. */
static void test_random_operations_match_a_simple_model(void)
{
    enum { RANGE = 200 };
    bool present[RANGE] = {false};
    size_t count = 0;
    Bst t;
    bst_init(&t);

    for (int step = 0; step < 20000; step++) {
        int key = (int)(test_rand() % RANGE);
        if (test_rand() % 2 == 0) {
            BstStatus s = bst_insert(&t, key);
            CHECK_EQ(s, present[key] ? BST_DUPLICATE : BST_OK);
            if (!present[key]) {
                count++;
            }
            present[key] = true;
        } else {
            bool removed = bst_remove(&t, key);
            CHECK_EQ(removed, present[key]);
            if (present[key]) {
                count--;
            }
            present[key] = false;
        }
        CHECK_EQ(t.size, count);
    }

    for (int key = 0; key < RANGE; key++) {
        CHECK_EQ(bst_contains(&t, key), present[key]);
    }
    Vec v;
    vec_init(&v);
    bst_inorder(&t, &v);
    int previous = -1;
    for (size_t i = 0; i < v.size; i++) {
        CHECK(v.data[i] > previous); /* strictement croissant : trié, sans doublon */
        previous = v.data[i];
    }
    vec_free(&v);
    bst_free(&t);
}

int main(void)
{
    RUN(test_insert_and_contains);
    RUN(test_duplicates_are_refused);
    RUN(test_min_max_and_empty_tree);
    RUN(test_height);
    RUN(test_remove_leaf);
    RUN(test_remove_node_with_one_child);
    RUN(test_remove_node_with_two_children);
    RUN(test_remove_when_successor_is_deep);
    RUN(test_remove_missing_key);
    RUN(test_remove_everything);
    RUN(test_random_operations_match_a_simple_model);
    return TEST_SUMMARY();
}
