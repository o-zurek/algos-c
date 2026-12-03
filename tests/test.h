#ifndef TEST_H
#define TEST_H

/*
 * Mini-framework de tests : trois macros, aucune dépendance.
 *
 *   CHECK(cond)       échoue si cond est faux
 *   CHECK_EQ(a, b)    échoue si a != b (et affiche les deux valeurs)
 *   RUN(fonction)     lance une fonction de test
 *   TEST_SUMMARY()    à retourner depuis main : 0 si tout est bon, 1 sinon
 *
 * Un test qui échoue n'arrête pas le programme : on voit tous les échecs d'un coup.
 */

#include <stdint.h>
#include <stdio.h>

static int g_checks = 0;
static int g_failures = 0;

/* Seuls les 20 premiers échecs sont affichés : une boucle de 100 000 tours
 * qui échoue ne doit pas noyer le terminal. Le total reste compté. */
static inline int test_should_print(void)
{
    if (g_failures == 21) {
        fprintf(stderr, "  (les échecs suivants ne sont pas affichés)\n");
    }
    return g_failures <= 20;
}

#define CHECK(cond)                                                              \
    do {                                                                         \
        g_checks++;                                                              \
        if (!(cond)) {                                                           \
            g_failures++;                                                        \
            if (test_should_print())                                             \
                fprintf(stderr, "  ECHEC %s:%d : %s\n", __FILE__, __LINE__, #cond); \
        }                                                                        \
    } while (0)

#define CHECK_EQ(a, b)                                                           \
    do {                                                                         \
        long long a_ = (long long)(a);                                           \
        long long b_ = (long long)(b);                                           \
        g_checks++;                                                              \
        if (a_ != b_) {                                                          \
            g_failures++;                                                        \
            if (test_should_print())                                             \
                fprintf(stderr, "  ECHEC %s:%d : %s == %s (obtenu %lld, attendu %lld)\n", \
                        __FILE__, __LINE__, #a, #b, a_, b_);                     \
        }                                                                        \
    } while (0)

#define RUN(fn)                                                                  \
    do {                                                                         \
        printf("  %s\n", #fn);                                                   \
        fn();                                                                    \
    } while (0)

#define TEST_SUMMARY()                                                           \
    (printf("%d vérifications, %d échec(s)\n", g_checks, g_failures),            \
     g_failures != 0)

/* Générateur pseudo-aléatoire déterministe (xorshift32) : les tests sont
 * « aléatoires » mais reproductibles à l'identique à chaque exécution. */
static inline uint32_t test_rand(void)
{
    static uint32_t state = 2463534242u;
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

#endif
