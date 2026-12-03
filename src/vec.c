#include "algos/vec.h"

#include <stdint.h>
#include <stdlib.h>

void vec_init(Vec *v)
{
    v->data = NULL;
    v->size = 0;
    v->capacity = 0;
}

void vec_free(Vec *v)
{
    free(v->data);
    vec_init(v);
}

bool vec_push(Vec *v, int value)
{
    if (v->size == v->capacity) {
        size_t new_capacity;
        if (v->capacity == 0) {
            new_capacity = 8;
        } else if (v->capacity > SIZE_MAX / sizeof(int) / 2) {
            return false; /* doubler dépasserait la taille maximale */
        } else {
            new_capacity = v->capacity * 2;
        }

        /* On range le résultat dans une variable À PART : si realloc échoue
         * il renvoie NULL, et écrire directement dans v->data ferait perdre
         * l'ancien bloc (fuite mémoire). */
        int *bigger = realloc(v->data, new_capacity * sizeof *bigger);
        if (bigger == NULL) {
            return false;
        }
        v->data = bigger;
        v->capacity = new_capacity;
    }
    v->data[v->size++] = value;
    return true;
}

bool vec_pop(Vec *v, int *out)
{
    if (v->size == 0) {
        return false;
    }
    v->size--;
    if (out != NULL) {
        *out = v->data[v->size];
    }
    return true;
}

bool vec_get(const Vec *v, size_t index, int *out)
{
    if (index >= v->size) {
        return false;
    }
    *out = v->data[index];
    return true;
}

bool vec_set(Vec *v, size_t index, int value)
{
    if (index >= v->size) {
        return false;
    }
    v->data[index] = value;
    return true;
}

void vec_clear(Vec *v)
{
    v->size = 0;
}
