#ifndef QUEUE_H
#define QUEUE_H

/*
 * EXERCICE 1 : une file (FIFO) d'entiers.
 *
 * « First In, First Out » : le premier arrivé est le premier servi,
 * comme une file d'attente à un guichet.
 *
 *   enqueue(1) enqueue(2) enqueue(3)   ->   sortie : 1, puis 2, puis 3
 *
 *   head -> [1|*]-> [2|*]-> [3|NULL]       on retire à la tête (head)
 *                            ^             on ajoute à la queue (tail)
 *   tail ────────────────────┘
 */

#include <stdbool.h>
#include <stddef.h>

typedef struct QueueNode {
    int value;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *head; /* prochain élément à sortir (NULL si vide) */
    QueueNode *tail; /* dernier élément arrivé    (NULL si vide) */
    size_t size;
} Queue;

void queue_init(Queue *q);

/* Libère tous les maillons. La file redevient vide et réutilisable. */
void queue_free(Queue *q);

/* Ajoute à la fin. false si la mémoire manque (la file reste inchangée). */
bool queue_enqueue(Queue *q, int value);

/* Retire le premier élément et l'écrit dans *out (out peut être NULL).
 * false si la file est vide (et *out n'est alors pas modifié). */
bool queue_dequeue(Queue *q, int *out);

/* Lit le premier élément SANS le retirer. false si la file est vide. */
bool queue_peek(const Queue *q, int *out);

bool queue_is_empty(const Queue *q);

#endif
