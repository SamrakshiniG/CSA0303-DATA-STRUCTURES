/* A simple allocation counter around stack.c (not a replacement for valgrind) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static long allocated = 0, freed = 0;

static void *t_malloc(size_t n)
{
    void *p = malloc(n);
    if (p != NULL) allocated++;
    return p;
}

static void t_free(void *p)
{
    if (p != NULL) freed++;
    free(p);
}

#define malloc t_malloc
#define free   t_free
#include "stack.c"

int main(int argc, char **argv)
{
    int destroy = !(argc > 1 && strcmp(argv[1], "nodestroy") == 0);
    Stack *s = st_create();
    int i;

    for (i = 0; i < 10000; i++)
        st_push(s, i);
    if (destroy)
        st_destroy(s);
    printf("%-20s blocks allocated %ld, freed %ld, leaked %ld\n",
           destroy ? "With st_destroy:" : "Without st_destroy:",
           allocated, freed, allocated - freed);
    return 0;
}
