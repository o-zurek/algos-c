/*
 * EXERCICE 1 : implémentez la file. C'est CE fichier que vous devez compléter.
 *
 * Lancer les tests :   make exercise-queue
 * Regarder la solution (seulement après avoir essayé !) :  solutions/queue/queue.c
 *
 * Conseils :
 *  - Inspirez-vous de src/list.c : une file est une liste dont on n'utilise
 *    que push_back (enqueue) et pop_front (dequeue).
 *  - Dessinez les pointeurs head et tail sur une feuille pour chaque cas :
 *    file vide, un seul élément, plusieurs éléments.
 *  - Piège classique : quand on retire le DERNIER élément, il faut aussi
 *    remettre tail à NULL, sinon tail pointe sur de la mémoire libérée.
 *  - Lisez les messages de test : chacun nomme le cas qui échoue.
 */

#include "queue.h"

#include <stdlib.h>

/* Déjà écrite pour vous montrer le style : une file vide n'a ni tête ni queue. */
void queue_init(Queue *q)
{
    q->head = NULL;
    q->tail = NULL;
    q->size = 0;
}

void queue_free(Queue *q)
{
    /* TODO : parcourir les maillons et les libérer un par un.
     * Attention : lire node->next AVANT de faire free(node). */
    (void)q;
}

bool queue_enqueue(Queue *q, int value)
{
    /* TODO : 1. allouer un maillon (malloc) et vérifier qu'il n'est pas NULL
     *        2. le brancher après tail (ou comme head si la file est vide)
     *        3. mettre à jour tail et size */
    (void)q;
    (void)value;
    return false;
}

bool queue_dequeue(Queue *q, int *out)
{
    /* TODO : 1. refuser si la file est vide
     *        2. écrire la valeur dans *out si out != NULL
     *        3. avancer head, libérer l'ancien maillon, mettre à jour size
     *        4. si la file est devenue vide, tail doit redevenir NULL */
    (void)q;
    (void)out;
    return false;
}

bool queue_peek(const Queue *q, int *out)
{
    /* TODO : comme dequeue, mais sans rien retirer. */
    (void)q;
    (void)out;
    return false;
}

bool queue_is_empty(const Queue *q)
{
    /* TODO */
    (void)q;
    return false;
}
