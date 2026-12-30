/* Task 6 and Task 11 measurements */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "stack_stats.h"

#ifdef GROW_BY_10
#define POLICY "Fixed +10"
#else
#define POLICY "Doubling"
#endif

static void show(const Stack *s, const char *when)
{
    printf("%s\n", when);
    printf("  Stack struct at %p : top=%lu capacity=%lu data=%p\n",
           (const void *)s, (unsigned long)st_size(s),
           (unsigned long)st_capacity(s), st_data(s));
    printf("  data array at %p   : %lu ints = %lu bytes\n", st_data(s),
           (unsigned long)st_capacity(s),
           (unsigned long)(st_capacity(s) * sizeof(int)));
}

int main(int argc, char **argv)
{
    Stack *s;
    int i;

    if (argc > 1 && strcmp(argv[1], "heap") == 0) {
        s = st_create();
        for (i = 1; i <= 4; i++)
            st_push(s, i * 10);
        show(s, "BEFORE growth (4 elements, array full):");
        st_push(s, 50);
        show(s, "AFTER pushing the 5th element:");
        st_destroy(s);
    } else {
        long reps = 0, calls = 0, copied = 0;
        clock_t start = clock(), now;
        do {        /* repeat for 0.5 s because clock() is coarse */
            s = st_create();
            for (i = 0; i < 100000; i++)
                st_push(s, i);
            calls = st_reallocs(s);
            copied = st_copied(s);
            st_destroy(s);
            reps++;
            now = clock();
        } while (now - start < CLOCKS_PER_SEC / 2);
        printf("%-10s realloc calls %6ld  elements copied %10ld  time %8.3f ms\n",
               POLICY, calls, copied,
               (double)(now - start) * 1000.0 / CLOCKS_PER_SEC / (double)reps);
    }
    return 0;
}
