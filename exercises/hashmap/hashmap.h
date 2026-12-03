#ifndef HASHMAP_H
#define HASHMAP_H

/*
 * EXERCICE 2 : une table de hachage (chaîne de caractères -> entier).
 *
 * C'est la structure derrière les dict de Python et les HashMap de Java.
 * Objectif : retrouver une valeur à partir de sa clé en O(1) en moyenne,
 * sans parcourir tous les éléments.
 *
 * PRINCIPE (« chaînage séparé »)
 *  1. Un tableau de « seaux » (buckets).
 *  2. Une fonction de hachage transforme la clé en un grand nombre.
 *     Le seau de la clé est : hash(clé) % nombre_de_seaux.
 *  3. Deux clés peuvent tomber dans le même seau (collision) : chaque seau
 *     contient donc une petite liste chaînée d'entrées.
 *
 *   seaux:  [0] -> NULL
 *           [1] -> ("lyon",3) -> ("nice",9) -> NULL     collision : même seau
 *           [2] -> ("paris",1) -> NULL
 *           [3] -> NULL
 *
 *  4. Si on ajoute trop d'entrées sans agrandir le tableau, les listes
 *     s'allongent et on retombe en O(n). Il faut donc AGRANDIR le tableau
 *     (le doubler) quand il est trop rempli, et replacer toutes les entrées.
 *
 * La structure est « opaque » : son contenu n'est visible que dans hashmap.c.
 * C'est à vous de choisir comment la représenter.
 */

#include <stdbool.h>
#include <stddef.h>

typedef struct HashMap HashMap;

/* Crée une table vide. NULL si la mémoire manque. */
HashMap *hashmap_create(void);

/* Libère la table, toutes ses entrées et les clés copiées. destroy(NULL) est permis. */
void hashmap_destroy(HashMap *m);

/* Associe value à key. Si key existe déjà, remplace sa valeur (la taille ne
 * change pas). La clé est COPIÉE : l'appelant peut ensuite modifier ou
 * libérer sa propre chaîne. false si m ou key vaut NULL, ou si la mémoire manque. */
bool hashmap_put(HashMap *m, const char *key, int value);

/* Cherche key. Si trouvée, écrit la valeur dans *value (value peut être NULL
 * pour simplement tester la présence) et retourne true. */
bool hashmap_get(const HashMap *m, const char *key, int *value);

/* Supprime key. false si elle n'existe pas. */
bool hashmap_remove(HashMap *m, const char *key);

/* Nombre d'entrées. */
size_t hashmap_size(const HashMap *m);

#endif
