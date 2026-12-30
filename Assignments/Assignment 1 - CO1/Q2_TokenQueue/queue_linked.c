/* Linked list implementation of the Queue ADT */
#include <stdlib.h>
#include "queue.h"

typedef struct Node {
    int token;
    struct Node *next;
} Node;

struct Queue {
    Node *head, *tail;
    int capacity, count;
};

Queue *q_create(int capacity)
{
    Queue *q = malloc(sizeof *q);
    if (q == NULL)
        return NULL;
    q->head = q->tail = NULL;
    q->capacity = capacity;     /* same limit as the specification */
    q->count = 0;
    return q;
}

int q_is_empty(const Queue *q) { return q->count == 0; }
int q_is_full(const Queue *q)  { return q->count == q->capacity; }
int q_size(const Queue *q)     { return q->count; }

QStatus q_enqueue(Queue *q, int token)
{
    Node *node;
    if (q_is_full(q))
        return Q_FULL;
    node = malloc(sizeof *node);
    if (node == NULL)
        return Q_FULL;          /* out of memory */
    node->token = token;
    node->next = NULL;
    if (q->tail == NULL)
        q->head = node;
    else
        q->tail->next = node;
    q->tail = node;
    q->count++;
    return Q_OK;
}

QStatus q_front(const Queue *q, int *token)
{
    if (q_is_empty(q))
        return Q_EMPTY;
    *token = q->head->token;
    return Q_OK;
}

QStatus q_dequeue(Queue *q, int *token)
{
    Node *old;
    if (q_front(q, token) == Q_EMPTY)
        return Q_EMPTY;
    old = q->head;
    q->head = old->next;
    if (q->head == NULL)
        q->tail = NULL;
    free(old);
    q->count--;
    return Q_OK;
}

void q_destroy(Queue *q)
{
    int token;
    if (q != NULL) {
        while (q_dequeue(q, &token) == Q_OK)
            ;
        free(q);
    }
}

int q_front_index(const Queue *q) { (void)q; return -1; }
int q_rear_index(const Queue *q)  { (void)q; return -1; }
const char *q_name(void)          { return "Linked list"; }

size_t q_bytes(const Queue *q)
{
    return sizeof *q + (size_t)q->count * sizeof(Node);
}
