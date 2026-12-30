/* Replays edits.txt using only stack.h */
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

int main(void)
{
    FILE *fp = fopen("edits.txt", "r");
    Stack *s = st_create();
    char line[64];
    long pushes = 0, pops = 0, failed = 0;
    int code, n, i, top;

    if (fp == NULL || s == NULL) {
        printf("Cannot open edits.txt or create the stack\n");
        return 1;
    }
    printf("%-14s %-12s %s\n", "Actions done", "Stack size", "Top");
    while (fgets(line, sizeof line, fp) != NULL) {
        if (sscanf(line, "U %d", &n) == 1) {            /* undo n actions */
            for (i = 0; i < n; i++) {
                if (st_pop(s, &code) == ST_OK)
                    pops++;
                else
                    failed++;                           /* nothing to undo */
            }
        } else if (sscanf(line, "%d", &code) == 1) {    /* new action */
            if (st_push(s, code) != ST_OK) {
                printf("Out of memory\n");
                break;
            }
            pushes++;
            if (pushes % 1000 == 0) {
                if (st_peek(s, &top) == ST_OK)
                    printf("%-14ld %-12lu %d\n", pushes,
                           (unsigned long)st_size(s), top);
                else
                    printf("%-14ld %-12d -\n", pushes, 0);
            }
        }
    }
    printf("\nPushes           : %ld\n", pushes);
    printf("Successful pops  : %ld\n", pops);
    printf("Undos on empty   : %ld\n", failed);
    printf("Final size       : %lu\n", (unsigned long)st_size(s));
    printf("Check: pushes - pops = %ld  ->  %s\n", pushes - pops,
           pushes - pops == (long)st_size(s) ? "VERIFIED" : "MISMATCH");
    fclose(fp);
#ifndef NO_DESTROY
    st_destroy(s);
#endif
    return 0;
}
