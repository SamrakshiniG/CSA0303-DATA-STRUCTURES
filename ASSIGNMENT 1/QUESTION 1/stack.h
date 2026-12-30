/* Stack ADT for undo history - Samrakshini G, 192511172 */
#ifndef STACK_H                 /* include guard */
#define STACK_H

#include <stddef.h>

typedef struct Stack Stack;     /* opaque: members are hidden */
typedef enum { ST_OK, ST_EMPTY, ST_NOMEM } StStatus;

Stack   *st_create(void);
void     st_destroy(Stack *s);
StStatus st_push(Stack *s, int value);
StStatus st_pop(Stack *s, int *value);
StStatus st_peek(const Stack *s, int *value);
size_t   st_size(const Stack *s);
int      st_is_empty(const Stack *s);

#endif
