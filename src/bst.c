#include "algos/bst.h"

#include <stdlib.h>

void bst_init(Bst *t)
{
    t->root = NULL;
    t->size = 0;
}

/*
 * Libération SANS récursion ni mémoire supplémentaire.
 * Astuce : tant que le nœud courant a un fils gauche, on fait une rotation
 * droite (le fils gauche prend la place du nœud). Quand il n'y a plus de fils
 * gauche, on peut libérer le nœud et passer au fils droit.
 * Une version récursive ferait déborder la pile sur un arbre très dégénéré.
 */
void bst_free(Bst *t)
{
    BstNode *cur = t->root;
    while (cur != NULL) {
        if (cur->left != NULL) {
            BstNode *l = cur->left;
            cur->left = l->right;
            l->right = cur;
            cur = l;
        } else {
            BstNode *next = cur->right;
            free(cur);
            cur = next;
        }
    }
    bst_init(t);
}

BstStatus bst_insert(Bst *t, int key)
{
    /* `link` pointe sur le POINTEUR à modifier (la racine, ou un champ
     * left/right d'un nœud). Quand on arrive sur un pointeur NULL, c'est
     * exactement là qu'il faut brancher le nouveau nœud : pas besoin de
     * garder une variable « parent ». */
    BstNode **link = &t->root;
    while (*link != NULL) {
        if (key == (*link)->key) {
            return BST_DUPLICATE;
        }
        link = key < (*link)->key ? &(*link)->left : &(*link)->right;
    }

    BstNode *node = malloc(sizeof *node);
    if (node == NULL) {
        return BST_NOMEM;
    }
    node->key = key;
    node->left = NULL;
    node->right = NULL;
    *link = node;
    t->size++;
    return BST_OK;
}

bool bst_contains(const Bst *t, int key)
{
    const BstNode *n = t->root;
    while (n != NULL) {
        if (key == n->key) {
            return true;
        }
        n = key < n->key ? n->left : n->right;
    }
    return false;
}

bool bst_remove(Bst *t, int key)
{
    BstNode **link = &t->root;
    while (*link != NULL && (*link)->key != key) {
        link = key < (*link)->key ? &(*link)->left : &(*link)->right;
    }
    if (*link == NULL) {
        return false;
    }

    BstNode *node = *link;
    if (node->left == NULL) {
        *link = node->right; /* 0 ou 1 fils (à droite) : il prend la place */
    } else if (node->right == NULL) {
        *link = node->left; /* 1 fils (à gauche) */
    } else {
        /* 2 fils : on le remplace par son SUCCESSEUR, le plus petit nœud du
         * sous-arbre droit (le plus à gauche). Il n'a pas de fils gauche,
         * donc on peut le détacher facilement. */
        BstNode **succ_link = &node->right;
        while ((*succ_link)->left != NULL) {
            succ_link = &(*succ_link)->left;
        }
        BstNode *succ = *succ_link;
        *succ_link = succ->right; /* détache le successeur */
        succ->left = node->left;
        succ->right = node->right;
        *link = succ;
    }

    free(node);
    t->size--;
    return true;
}

bool bst_min(const Bst *t, int *out)
{
    const BstNode *n = t->root;
    if (n == NULL) {
        return false;
    }
    while (n->left != NULL) {
        n = n->left;
    }
    *out = n->key;
    return true;
}

bool bst_max(const Bst *t, int *out)
{
    const BstNode *n = t->root;
    if (n == NULL) {
        return false;
    }
    while (n->right != NULL) {
        n = n->right;
    }
    *out = n->key;
    return true;
}

static size_t height_of(const BstNode *n)
{
    if (n == NULL) {
        return 0;
    }
    size_t l = height_of(n->left);
    size_t r = height_of(n->right);
    return 1 + (l > r ? l : r);
}

size_t bst_height(const Bst *t)
{
    return height_of(t->root);
}

static bool inorder_of(const BstNode *n, Vec *out)
{
    if (n == NULL) {
        return true;
    }
    return inorder_of(n->left, out) && vec_push(out, n->key) && inorder_of(n->right, out);
}

bool bst_inorder(const Bst *t, Vec *out)
{
    return inorder_of(t->root, out);
}
