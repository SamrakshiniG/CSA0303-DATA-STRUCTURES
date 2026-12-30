/* Task 11: increases factorial recursion depth until the program crashes */
#include <stdio.h>
#include <stdint.h>

static uintptr_t first;
static unsigned long frame;

static unsigned long fact_deep(unsigned long n, unsigned long depth)
{
    volatile char marker = 0;               /* a local in this frame */

    if (depth == 1)
        first = (uintptr_t)&marker;
    if (depth == 2) {
        uintptr_t second = (uintptr_t)&marker;
        frame = (unsigned long)(first > second ? first - second : second - first);
        printf("Stack used by one call = %lu bytes\n\n", frame);
    }
    if (depth % 2000 == 0) {
        printf("depth %8lu   stack used about %6lu KB\n",
               depth, depth * frame / 1024);
        fflush(stdout);
    }
    if (n <= 1)
        return 1;
    return n * fact_deep(n - 1, depth + 1) + (unsigned long)marker;
}

int main(void)
{
    fact_deep(100000000UL, 1);      /* far deeper than the stack allows */
    return 0;
}
