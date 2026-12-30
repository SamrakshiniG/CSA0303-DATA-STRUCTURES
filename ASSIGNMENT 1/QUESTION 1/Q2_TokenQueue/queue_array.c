/* Circular array implementation of the Queue ADT */
#include <stdlib.h>
#include "queue.h"

struct Queue {
    int *items;
    int capacity, front, rear, count;
};

Queue *q_create(int capacity)
{
    Queue *q = malloc(sizeof *q);
    if (q == NULL)
        return NULL;
    q->items = malloc((size_t)capacity * sizeof *q->items);
    if (q->items == NULL) {
        free(q);
        return NULL;
    }
    q->capacity = capacity;
    q->front = 0;
    q->rear = -1;
    q->count = 0;
    return q;
}

void q_destroy(Queue *q)
{
    if (q != NULL) {
        free(q->items);
        free(q);
    }
}

int q_is_empty(const Queue *q) { return q->count == 0; }
int q_is_full(const Queue *q)  { return q->count == q->capacity; }
int q_size(const Queue *q)     { return q->count; }

QStatus q_enqueue(Queue *q, int token)
{
    if (q_is_full(q))
        return Q_FULL;
    q->rear = (q->rear + 1) % q->capacity;     /* wrap around */
    q->items[q->rear] = token;
    q->count++;
    return Q_OK;
}

QStatus q_front(const Queue *q, int *token)
{
    if (q_is_empty(q))
        return Q_EMPTY;
    *token = q->items[q->front];
    return Q_OK;
}

QStatus q_dequeue(Queue *q, int *token)
{
    if (q_front(q, token) == Q_EMPTY)
        return Q_EMPTY;
    q->front = (q->front + 1) % q->capacity;
    q->count--;
    return Q_OK;
}

int q_front_index(const Queue *q) { return q->front; }
int q_rear_index(const Queue *q)  { return q->rear; }
const char *q_name(void)          { return "Circular array"; }

size_t q_bytes(const Queue *q)
{
    return sizeof *q + (size_t)q->capacity * sizeof *q->items;
}
