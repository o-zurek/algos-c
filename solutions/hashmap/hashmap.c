/*
 * SOLUTION de l'exercice 2. À ne lire qu'après avoir essayé par vous-même !
 */

#include "hashmap.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 16

typedef struct Entry {
    char *key; /* copie privée de la clé */
    int value;
    struct Entry *next; /* entrée suivante dans le même seau */
} Entry;

struct HashMap {
    Entry **buckets;
    size_t capacity; /* nombre de seaux */
    size_t size;     /* nombre d'entrées */
};

/* FNV-1a : on mélange chaque octet de la clé dans un nombre de 64 bits. */
static uint64_t hash_string(const char *s)
{
    uint64_t h = 14695981039346656037ULL;
    for (; *s != '\0'; s++) {
        h ^= (unsigned char)*s;
        h *= 1099511628211ULL;
    }
    return h;
}

static size_t bucket_index(const char *key, size_t capacity)
{
    return (size_t)(hash_string(key) % capacity);
}

HashMap *hashmap_create(void)
{
    HashMap *m = malloc(sizeof *m);
    if (m == NULL) {
        return NULL;
    }
    m->buckets = calloc(INITIAL_CAPACITY, sizeof *m->buckets);
    if (m->buckets == NULL) {
        free(m);
        return NULL;
    }
    m->capacity = INITIAL_CAPACITY;
    m->size = 0;
    return m;
}

void hashmap_destroy(HashMap *m)
{
    if (m == NULL) {
        return;
    }
    for (size_t i = 0; i < m->capacity; i++) {
        Entry *e = m->buckets[i];
        while (e != NULL) {
            Entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(m->buckets);
    free(m);
}

/* Double le nombre de seaux et replace chaque entrée dans son nouveau seau.
 * Aucune entrée n'est réallouée : on déplace seulement des pointeurs. */
static bool grow(HashMap *m)
{
    if (m->capacity > SIZE_MAX / sizeof(Entry *) / 2) {
        return false;
    }
    size_t new_capacity = m->capacity * 2;
    Entry **new_buckets = calloc(new_capacity, sizeof *new_buckets);
    if (new_buckets == NULL) {
        return false;
    }

    for (size_t i = 0; i < m->capacity; i++) {
        Entry *e = m->buckets[i];
        while (e != NULL) {
            Entry *next = e->next;
            size_t j = bucket_index(e->key, new_capacity);
            e->next = new_buckets[j];
            new_buckets[j] = e;
            e = next;
        }
    }
    free(m->buckets);
    m->buckets = new_buckets;
    m->capacity = new_capacity;
    return true;
}

static Entry *find_entry(const HashMap *m, const char *key)
{
    for (Entry *e = m->buckets[bucket_index(key, m->capacity)]; e != NULL; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            return e;
        }
    }
    return NULL;
}

bool hashmap_put(HashMap *m, const char *key, int value)
{
    if (m == NULL || key == NULL) {
        return false;
    }

    Entry *existing = find_entry(m, key);
    if (existing != NULL) {
        existing->value = value;
        return true;
    }

    /* Facteur de charge : au-delà de 75 % de seaux « remplis », on agrandit.
     * Si l'agrandissement échoue, on continue quand même (juste plus lent). */
    if ((m->size + 1) * 4 > m->capacity * 3) {
        (void)grow(m);
    }

    size_t key_length = strlen(key) + 1;
    Entry *e = malloc(sizeof *e);
    if (e == NULL) {
        return false;
    }
    e->key = malloc(key_length);
    if (e->key == NULL) {
        free(e);
        return false;
    }
    memcpy(e->key, key, key_length);
    e->value = value;

    size_t i = bucket_index(key, m->capacity);
    e->next = m->buckets[i];
    m->buckets[i] = e;
    m->size++;
    return true;
}

bool hashmap_get(const HashMap *m, const char *key, int *value)
{
    if (m == NULL || key == NULL) {
        return false;
    }
    const Entry *e = find_entry(m, key);
    if (e == NULL) {
        return false;
    }
    if (value != NULL) {
        *value = e->value;
    }
    return true;
}

bool hashmap_remove(HashMap *m, const char *key)
{
    if (m == NULL || key == NULL) {
        return false;
    }
    /* `link` pointe sur le pointeur qui désigne l'entrée courante : pour la
     * dé-chaîner, il suffit de le faire pointer sur la suivante. */
    Entry **link = &m->buckets[bucket_index(key, m->capacity)];
    while (*link != NULL && strcmp((*link)->key, key) != 0) {
        link = &(*link)->next;
    }
    if (*link == NULL) {
        return false;
    }
    Entry *doomed = *link;
    *link = doomed->next;
    free(doomed->key);
    free(doomed);
    m->size--;
    return true;
}

size_t hashmap_size(const HashMap *m)
{
    return m == NULL ? 0 : m->size;
}
