/* Extra measurements of the array stack, used only by experiments */
#ifndef STACK_STATS_H
#define STACK_STATS_H
#include "stack.h"

long   st_reallocs(const Stack *s);
long   st_copied(const Stack *s);
size_t st_capacity(const Stack *s);
const void *st_data(const Stack *s);

#endif
