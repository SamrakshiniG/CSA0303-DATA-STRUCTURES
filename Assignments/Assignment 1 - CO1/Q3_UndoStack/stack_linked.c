/* Linked list implementation of the same stack.h */
#include <stdlib.h>
#include "stack.h"

typedef struct Node {
    int value;
    struct Node *next;
} Node;

struct Stack {
    Node *head;
    size_t size;
};

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (s != NULL) {
        s->head = NULL;
        s->size = 0;
    }
    return s;
}

StStatus st_push(Stack *s, int value)
{
    Node *n = malloc(sizeof *n);
    if (n == NULL)
        return ST_NOMEM;
    n->value = value;
    n->next = s->head;
    s->head = n;
    s->size++;
    return ST_OK;
}

StStatus st_peek(const Stack *s, int *value)
{
    if (s->head == NULL)
        return ST_EMPTY;
    *value = s->head->value;
    return ST_OK;
}

StStatus st_pop(Stack *s, int *value)
{
    Node *old = s->head;
    if (st_peek(s, value) == ST_EMPTY)
        return ST_EMPTY;
    s->head = old->next;
    free(old);
    s->size--;
    return ST_OK;
}

void st_destroy(Stack *s)
{
    int v;
    if (s != NULL) {
        while (st_pop(s, &v) == ST_OK)
            ;
        free(s);
    }
}

size_t st_size(const Stack *s)  { return s->size; }
int st_is_empty(const Stack *s) { return s->size == 0; }
