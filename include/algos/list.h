#ifndef ALGOS_LIST_H
#define ALGOS_LIST_H

/*
 * Liste simplement chaînée d'entiers.
 *
 * Chaque maillon (ListNode) contient une valeur et un POINTEUR vers le maillon
 * suivant. On garde aussi un pointeur `tail` vers le dernier maillon pour que
 * l'ajout en fin soit en O(1) au lieu de O(n).
 *
 *   head -> [3|*]-> [7|*]-> [1|NULL]
 *                            ^
 *   tail ────────────────────┘
 */

#include <stdbool.h>
#include <stddef.h>

typedef struct ListNode {
    int value;
    struct ListNode *next;
} ListNode;

typedef struct {
    ListNode *head;
    ListNode *tail;
    size_t size;
} List;

void list_init(List *l);
void list_free(List *l);

bool list_push_front(List *l, int value);          /* O(1) */
bool list_push_back(List *l, int value);           /* O(1) grâce à tail */
bool list_pop_front(List *l, int *out);            /* O(1), false si vide */
bool list_remove(List *l, int value);              /* O(n), 1re occurrence */
bool list_contains(const List *l, int value);      /* O(n) */
void list_reverse(List *l);                        /* O(n), sans allocation */

#endif
