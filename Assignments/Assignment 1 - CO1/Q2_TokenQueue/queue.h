/* Queue ADT interface (CSA03 Assignment 1, Q2) - Samrakshini G, 192511172 */
#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

#ifndef N
#define N 5                     /* capacity of the token queue */
#endif

typedef struct Queue Queue;     /* the driver cannot see inside */
typedef enum { Q_OK, Q_EMPTY, Q_FULL } QStatus;

Queue  *q_create(int capacity);
void    q_destroy(Queue *q);
QStatus q_enqueue(Queue *q, int token);
QStatus q_dequeue(Queue *q, int *token);
QStatus q_front(const Queue *q, int *token);
int     q_is_empty(const Queue *q);
int     q_is_full(const Queue *q);
int     q_size(const Queue *q);

/* used to report the queue state; -1 means "no index" */
int     q_front_index(const Queue *q);
int     q_rear_index(const Queue *q);
const char *q_name(void);
size_t  q_bytes(const Queue *q);    /* memory held by the queue */

#endif
