/* This file must NOT compile: struct Stack is hidden */
#include <stdio.h>
#include "stack.h"

int main(void)
{
    Stack *s = st_create();
    printf("%d\n", (int)s->top);
    return 0;
}
