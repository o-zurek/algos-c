#ifndef ALGOS_BST_H
#define ALGOS_BST_H

/*
 * Arbre binaire de recherche (BST) d'entiers, sans doublons.
 *
 * Règle : pour chaque nœud, tout ce qui est dans son sous-arbre gauche est
 * plus petit, tout ce qui est à droite est plus grand. On élimine donc la
 * moitié des candidats à chaque comparaison : recherche en O(h), où h est la
 * hauteur de l'arbre.
 *
 * LIMITE : cet arbre n'est PAS équilibré. Si on insère 1, 2, 3, 4… dans
 * l'ordre, il devient une liste (h = n) et tout redevient O(n).
 * Les arbres AVL ou rouge-noir règlent ce problème (voir idées d'extension).
 */

#include "algos/vec.h"

#include <stdbool.h>
#include <stddef.h>

typedef struct BstNode {
    int key;
    struct BstNode *left;
    struct BstNode *right;
} BstNode;

typedef struct {
    BstNode *root;
    size_t size;
} Bst;

typedef enum { BST_OK, BST_DUPLICATE, BST_NOMEM } BstStatus;

void bst_init(Bst *t);
void bst_free(Bst *t);
BstStatus bst_insert(Bst *t, int key);
bool bst_contains(const Bst *t, int key);
bool bst_remove(Bst *t, int key);
bool bst_min(const Bst *t, int *out);
bool bst_max(const Bst *t, int *out);

/* Hauteur : 0 pour un arbre vide, 1 pour un seul nœud. */
size_t bst_height(const Bst *t);

/* Parcours infixe (gauche, nœud, droite) : donne les clés TRIÉES. */
bool bst_inorder(const Bst *t, Vec *out);

#endif
