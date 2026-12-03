#include "algos/list.h"

#include <stdlib.h>

void list_init(List *l)
{
    l->head = NULL;
    l->tail = NULL;
    l->size = 0;
}

void list_free(List *l)
{
    ListNode *node = l->head;
    while (node != NULL) {
        ListNode *next = node->next; /* à lire AVANT de libérer le maillon */
        free(node);
        node = next;
    }
    list_init(l);
}

static ListNode *node_new(int value, ListNode *next)
{
    ListNode *node = malloc(sizeof *node);
    if (node != NULL) {
        node->value = value;
        node->next = next;
    }
    return node;
}

bool list_push_front(List *l, int value)
{
    ListNode *node = node_new(value, l->head);
    if (node == NULL) {
        return false;
    }
    l->head = node;
    if (l->tail == NULL) { /* la liste était vide */
        l->tail = node;
    }
    l->size++;
    return true;
}

bool list_push_back(List *l, int value)
{
    ListNode *node = node_new(value, NULL);
    if (node == NULL) {
        return false;
    }
    if (l->tail != NULL) {
        l->tail->next = node;
    } else {
        l->head = node;
    }
    l->tail = node;
    l->size++;
    return true;
}

bool list_pop_front(List *l, int *out)
{
    ListNode *node = l->head;
    if (node == NULL) {
        return false;
    }
    if (out != NULL) {
        *out = node->value;
    }
    l->head = node->next;
    if (l->head == NULL) { /* on vient de retirer le dernier maillon */
        l->tail = NULL;
    }
    free(node);
    l->size--;
    return true;
}

bool list_remove(List *l, int value)
{
    ListNode *prev = NULL;
    ListNode *cur = l->head;
    while (cur != NULL && cur->value != value) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) {
        return false;
    }
    if (prev != NULL) {
        prev->next = cur->next;
    } else {
        l->head = cur->next;
    }
    if (cur == l->tail) { /* on retire le dernier : tail recule */
        l->tail = prev;
    }
    free(cur);
    l->size--;
    return true;
}

bool list_contains(const List *l, int value)
{
    for (const ListNode *n = l->head; n != NULL; n = n->next) {
        if (n->value == value) {
            return true;
        }
    }
    return false;
}

void list_reverse(List *l)
{
    /* On retourne chaque flèche : au lieu de « a -> b », on veut « a <- b ».
     * Trois pointeurs suffisent, aucune allocation. */
    ListNode *prev = NULL;
    ListNode *cur = l->head;
    l->tail = l->head; /* l'ancien premier devient le dernier */
    while (cur != NULL) {
        ListNode *next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = next;
    }
    l->head = prev;
}
