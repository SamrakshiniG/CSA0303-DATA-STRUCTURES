/* Dynamic array implementation. Compile with -DGROW_BY_10 for +10 growth */
#include <stdlib.h>
#include "stack.h"
#include "stack_stats.h"

struct Stack {
    int *data;
    size_t top;             /* number of elements */
    size_t capacity;
    long reallocs, copied;
};

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (s == NULL)
        return NULL;
    s->capacity = 4;
    s->top = 0;
    s->reallocs = s->copied = 0;
    s->data = malloc(s->capacity * sizeof *s->data);
    if (s->data == NULL) {
        free(s);
        return NULL;
    }
    return s;
}

void st_destroy(Stack *s)
{
    if (s != NULL) {
        free(s->data);
        free(s);
    }
}

static StStatus grow(Stack *s)
{
#ifdef GROW_BY_10
    size_t bigger = s->capacity + 10;
#else
    size_t bigger = s->capacity * 2;
#endif
    int *p = realloc(s->data, bigger * sizeof *p);
    if (p == NULL)
        return ST_NOMEM;            /* old array is still valid */
    s->data = p;
    s->capacity = bigger;
    s->reallocs++;
    s->copied += (long)s->top;      /* elements a move has to copy */
    return ST_OK;
}

StStatus st_push(Stack *s, int value)
{
    if (s->top == s->capacity && grow(s) != ST_OK)
        return ST_NOMEM;
    s->data[s->top++] = value;
    return ST_OK;
}

StStatus st_peek(const Stack *s, int *value)
{
    if (s->top == 0)
        return ST_EMPTY;
    *value = s->data[s->top - 1];
    return ST_OK;
}

StStatus st_pop(Stack *s, int *value)
{
    if (st_peek(s, value) == ST_EMPTY)
        return ST_EMPTY;
    s->top--;
    return ST_OK;
}

size_t st_size(const Stack *s)   { return s->top; }
int st_is_empty(const Stack *s)  { return s->top == 0; }

long st_reallocs(const Stack *s)      { return s->reallocs; }
long st_copied(const Stack *s)        { return s->copied; }
size_t st_capacity(const Stack *s)    { return s->capacity; }
const void *st_data(const Stack *s)   { return s->data; }
