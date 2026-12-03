/*
 * SOLUTION de l'exercice 1. À ne lire qu'après avoir essayé par vous-même !
 */

#include "queue.h"

#include <stdlib.h>

void queue_init(Queue *q)
{
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

void queue_free(Queue *q)
{
    QueueNode *node = q->head;
    while (node != NULL) {
        QueueNode *next = node->next; /* à lire AVANT free */
        free(node);
        node = next;
    }
    queue_init(q);
}

bool queue_enqueue(Queue *q, int value)
{
    QueueNode *node = malloc(sizeof *node);
    if (node == NULL) {
        return false; /* la file n'a pas été modifiée */
    }
    node->value = value;
    node->next = NULL;

    if (q->tail != NULL) {
        q->tail->next = node; /* file non vide : on accroche après le dernier */
    } else {
        q->head = node; /* file vide : le nouveau maillon est aussi la tête */
    }
    q->tail = node;
    q->size++;
    return true;
}

bool queue_dequeue(Queue *q, int *out)
{
    QueueNode *node = q->head;
    if (node == NULL) {
        return false;
    }
    if (out != NULL) {
        *out = node->value;
    }
    q->head = node->next;
    if (q->head == NULL) {
        q->tail = NULL; /* on vient de retirer le dernier : sinon tail pendouille */
    }
    free(node);
    q->size--;
    return true;
}

bool queue_peek(const Queue *q, int *out)
{
    if (q->head == NULL) {
        return false;
    }
    *out = q->head->value;
    return true;
}

bool queue_is_empty(const Queue *q)
{
    return q->head == NULL;
}
