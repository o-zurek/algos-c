#include "hashmap.h"
#include "test.h"

#include <limits.h>
#include <stdio.h>
#include <string.h>

/* Crée une table ou quitte le test proprement (sans planter) si l'exercice
 * n'est pas encore fait. */
#define NEW_MAP(m)                                  \
    HashMap *m = hashmap_create();                  \
    CHECK(m != NULL);                               \
    if (m == NULL) {                                \
        return;                                     \
    }

static void test_new_map_is_empty(void)
{
    NEW_MAP(m);
    CHECK_EQ(hashmap_size(m), 0);
    int v;
    CHECK(!hashmap_get(m, "absent", &v));
    CHECK(!hashmap_remove(m, "absent"));
    hashmap_destroy(m);
}

static void test_put_and_get(void)
{
    NEW_MAP(m);
    CHECK(hashmap_put(m, "paris", 1));
    CHECK(hashmap_put(m, "lyon", 2));
    CHECK(hashmap_put(m, "nice", 3));
    CHECK_EQ(hashmap_size(m), 3);

    int v = 0;
    CHECK(hashmap_get(m, "lyon", &v));
    CHECK_EQ(v, 2);
    CHECK(hashmap_get(m, "paris", &v));
    CHECK_EQ(v, 1);
    CHECK(hashmap_get(m, "nice", &v));
    CHECK_EQ(v, 3);
    CHECK(!hashmap_get(m, "Lyon", &v)); /* sensible à la casse */
    CHECK(!hashmap_get(m, "lyo", &v));  /* un préfixe n'est pas la clé */
    CHECK(!hashmap_get(m, "lyons", &v));
    hashmap_destroy(m);
}

static void test_put_existing_key_updates_value(void)
{
    NEW_MAP(m);
    hashmap_put(m, "k", 1);
    CHECK(hashmap_put(m, "k", 2));
    CHECK_EQ(hashmap_size(m), 1); /* pas de doublon */
    int v = 0;
    CHECK(hashmap_get(m, "k", &v));
    CHECK_EQ(v, 2);
    hashmap_destroy(m);
}

static void test_get_with_null_value_pointer_tests_presence(void)
{
    NEW_MAP(m);
    hashmap_put(m, "k", 1);
    CHECK(hashmap_get(m, "k", NULL));
    CHECK(!hashmap_get(m, "autre", NULL));
    hashmap_destroy(m);
}

static void test_remove(void)
{
    NEW_MAP(m);
    hashmap_put(m, "a", 1);
    hashmap_put(m, "b", 2);
    hashmap_put(m, "c", 3);

    CHECK(hashmap_remove(m, "b"));
    CHECK_EQ(hashmap_size(m), 2);
    int v;
    CHECK(!hashmap_get(m, "b", &v));
    CHECK(hashmap_get(m, "a", &v));
    CHECK(hashmap_get(m, "c", &v));
    CHECK(!hashmap_remove(m, "b")); /* déjà supprimée */

    CHECK(hashmap_put(m, "b", 20)); /* on peut la remettre */
    CHECK(hashmap_get(m, "b", &v));
    CHECK_EQ(v, 20);
    hashmap_destroy(m);
}

/* La table doit COPIER la clé : l'appelant a le droit de réutiliser son tampon. */
static void test_key_is_copied(void)
{
    NEW_MAP(m);
    char buffer[16];
    strcpy(buffer, "original");
    CHECK(hashmap_put(m, buffer, 5));
    strcpy(buffer, "modifie!"); /* on écrase la chaîne de l'appelant */

    int v = 0;
    CHECK(hashmap_get(m, "original", &v));
    CHECK_EQ(v, 5);
    CHECK(!hashmap_get(m, "modifie!", &v));
    hashmap_destroy(m);
}

static void test_empty_string_and_extreme_values(void)
{
    NEW_MAP(m);
    CHECK(hashmap_put(m, "", 0)); /* la chaîne vide est une clé valide */
    CHECK(hashmap_put(m, "min", INT_MIN));
    CHECK(hashmap_put(m, "max", INT_MAX));
    int v = 1;
    CHECK(hashmap_get(m, "", &v));
    CHECK_EQ(v, 0);
    CHECK(hashmap_get(m, "min", &v));
    CHECK_EQ(v, INT_MIN);
    CHECK(hashmap_get(m, "max", &v));
    CHECK_EQ(v, INT_MAX);
    hashmap_destroy(m);
}

static void test_null_arguments_are_handled(void)
{
    NEW_MAP(m);
    int v = 0;
    CHECK(!hashmap_put(m, NULL, 1));
    CHECK(!hashmap_get(m, NULL, &v));
    CHECK(!hashmap_remove(m, NULL));
    CHECK(!hashmap_put(NULL, "k", 1));
    CHECK(!hashmap_get(NULL, "k", &v));
    CHECK(!hashmap_remove(NULL, "k"));
    CHECK_EQ(hashmap_size(NULL), 0);
    hashmap_destroy(NULL); /* ne doit pas planter */
    hashmap_destroy(m);
}

/* 100 000 clés : impossible sans redimensionnement (les listes feraient des
 * milliers d'entrées et le test durerait des minutes). */
static void test_many_keys_force_resizing(void)
{
    NEW_MAP(m);
    char key[32];
    enum { N = 100000 };

    for (int i = 0; i < N; i++) {
        snprintf(key, sizeof key, "cle-%d", i);
        CHECK(hashmap_put(m, key, i));
    }
    CHECK_EQ(hashmap_size(m), N);

    for (int i = 0; i < N; i++) {
        snprintf(key, sizeof key, "cle-%d", i);
        int v = -1;
        CHECK(hashmap_get(m, key, &v));
        CHECK_EQ(v, i);
    }

    /* On supprime les clés paires : les impaires doivent rester intactes. */
    for (int i = 0; i < N; i += 2) {
        snprintf(key, sizeof key, "cle-%d", i);
        CHECK(hashmap_remove(m, key));
    }
    CHECK_EQ(hashmap_size(m), N / 2);
    for (int i = 0; i < N; i++) {
        snprintf(key, sizeof key, "cle-%d", i);
        CHECK_EQ(hashmap_get(m, key, NULL), i % 2 == 1);
    }
    hashmap_destroy(m);
}

/* Beaucoup de clés très proches : une mauvaise fonction de hachage (par
 * exemple « somme des lettres ») fait collisionner « ab » et « ba ». */
static void test_similar_keys_do_not_get_mixed_up(void)
{
    NEW_MAP(m);
    const char *keys[] = {"ab", "ba", "abc", "acb", "bac", "bca", "cab", "cba", "a", "b", "c"};
    size_t count = sizeof keys / sizeof keys[0];
    for (size_t i = 0; i < count; i++) {
        CHECK(hashmap_put(m, keys[i], (int)i));
    }
    CHECK_EQ(hashmap_size(m), count);
    for (size_t i = 0; i < count; i++) {
        int v = -1;
        CHECK(hashmap_get(m, keys[i], &v));
        CHECK_EQ(v, (int)i);
    }
    hashmap_destroy(m);
}

/* Test « par modèle » : on compare la table à un simple tableau de valeurs. */
static void test_random_operations_match_a_simple_model(void)
{
    enum { KEYS = 300 };
    NEW_MAP(m);
    bool present[KEYS] = {false};
    int value[KEYS] = {0};
    size_t count = 0;
    char key[16];

    for (int step = 0; step < 30000; step++) {
        int k = (int)(test_rand() % KEYS);
        snprintf(key, sizeof key, "k%d", k);
        switch (test_rand() % 3) {
        case 0: {
            int v = (int)(test_rand() % 1000);
            CHECK(hashmap_put(m, key, v));
            if (!present[k]) {
                count++;
            }
            present[k] = true;
            value[k] = v;
            break;
        }
        case 1: {
            bool removed = hashmap_remove(m, key);
            CHECK_EQ(removed, present[k]);
            if (present[k]) {
                count--;
            }
            present[k] = false;
            break;
        }
        default: {
            int v = -1;
            bool found = hashmap_get(m, key, &v);
            CHECK_EQ(found, present[k]);
            if (found) {
                CHECK_EQ(v, value[k]);
            }
        }
        }
        CHECK_EQ(hashmap_size(m), count);
    }
    hashmap_destroy(m);
}

int main(void)
{
    RUN(test_new_map_is_empty);
    RUN(test_put_and_get);
    RUN(test_put_existing_key_updates_value);
    RUN(test_get_with_null_value_pointer_tests_presence);
    RUN(test_remove);
    RUN(test_key_is_copied);
    RUN(test_empty_string_and_extreme_values);
    RUN(test_null_arguments_are_handled);
    RUN(test_many_keys_force_resizing);
    RUN(test_similar_keys_do_not_get_mixed_up);
    RUN(test_random_operations_match_a_simple_model);
    return TEST_SUMMARY();
}
