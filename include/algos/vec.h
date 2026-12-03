#ifndef ALGOS_VEC_H
#define ALGOS_VEC_H

/*
 * Tableau dynamique d'entiers (comme std::vector en C++ ou list en Python).
 *
 * Idée clé : quand le tableau est plein, on DOUBLE sa capacité avec realloc.
 * Un ajout coûte parfois O(n) (la copie), mais en moyenne O(1) :
 * c'est ce qu'on appelle un coût « amorti ».
 */

#include <stdbool.h>
#include <stddef.h>

typedef struct {
    int *data;        /* bloc mémoire alloué sur le tas (NULL si vide) */
    size_t size;      /* nombre d'éléments utilisés */
    size_t capacity;  /* nombre d'éléments que le bloc peut contenir */
} Vec;

/* Initialise un Vec vide (aucune allocation). */
void vec_init(Vec *v);

/* Libère la mémoire. Le Vec redevient vide et réutilisable. */
void vec_free(Vec *v);

/* Ajoute à la fin. Retourne false si la mémoire est insuffisante
 * (le Vec reste alors valide et inchangé). */
bool vec_push(Vec *v, int value);

/* Retire le dernier élément (écrit dans *out si out != NULL). false si vide. */
bool vec_pop(Vec *v, int *out);

/* Lecture / écriture avec vérification des bornes. false si index invalide. */
bool vec_get(const Vec *v, size_t index, int *out);
bool vec_set(Vec *v, size_t index, int value);

/* Vide le tableau sans libérer la mémoire (la capacité est conservée). */
void vec_clear(Vec *v);

#endif
