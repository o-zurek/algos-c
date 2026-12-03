/*
 * EXERCICE 2 : implémentez la table de hachage. C'est CE fichier à compléter.
 *
 * Lancer les tests :   make exercise-hashmap
 * Solution (après avoir essayé !) :  solutions/hashmap/hashmap.c
 *
 * Plan de travail conseillé (faites tester après CHAQUE étape) :
 *
 *  1. Définissez les structures :
 *       struct Entry   { char *key; int value; struct Entry *next; };
 *       struct HashMap { struct Entry **buckets; size_t capacity; size_t size; };
 *     et écrivez hashmap_create / hashmap_destroy.
 *
 *  2. Écrivez une fonction de hachage. Une classique, simple et efficace,
 *     est FNV-1a :
 *         uint64_t h = 14695981039346656037ULL;
 *         pour chaque octet c de la clé :  h ^= c;  h *= 1099511628211ULL;
 *     (Surtout PAS « return 0; » : tout tomberait dans le même seau.)
 *
 *  3. hashmap_get : seau = hash % capacity, puis parcourir la liste du seau
 *     en comparant les clés avec strcmp.
 *
 *  4. hashmap_put : si la clé existe, changer la valeur. Sinon créer une
 *     entrée (n'oubliez pas de COPIER la clé : malloc(strlen(key) + 1) puis
 *     memcpy) et l'ajouter en tête de la liste du seau.
 *
 *  5. hashmap_remove : parcourez la liste avec un pointeur sur pointeur
 *     (comme bst_remove dans src/bst.c) pour dé-chaîner l'entrée sans variable
 *     « précédent ». Libérez la clé ET l'entrée.
 *
 *  6. Redimensionnement : quand size dépasse 75 % de capacity, allouez un
 *     tableau deux fois plus grand et replacez CHAQUE entrée existante dans le
 *     nouveau (le seau change, car capacity a changé). Inutile de réallouer
 *     les entrées : on déplace simplement les pointeurs.
 *     Le test « beaucoup de clés » devient très lent sans cette étape.
 */

#include "hashmap.h"

#include <stdlib.h>

HashMap *hashmap_create(void)
{
    /* TODO */
    return NULL;
}

void hashmap_destroy(HashMap *m)
{
    /* TODO */
    (void)m;
}

bool hashmap_put(HashMap *m, const char *key, int value)
{
    /* TODO */
    (void)m;
    (void)key;
    (void)value;
    return false;
}

bool hashmap_get(const HashMap *m, const char *key, int *value)
{
    /* TODO */
    (void)m;
    (void)key;
    (void)value;
    return false;
}

bool hashmap_remove(HashMap *m, const char *key)
{
    /* TODO */
    (void)m;
    (void)key;
    return false;
}

size_t hashmap_size(const HashMap *m)
{
    /* TODO */
    (void)m;
    return 0;
}
