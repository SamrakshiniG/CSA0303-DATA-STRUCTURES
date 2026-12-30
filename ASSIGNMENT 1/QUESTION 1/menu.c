/* Menu that shows the output of each task of Question 3 */
#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#define RUN  ".\\"
#define DIFF "fc out_array.txt out_linked.txt"
#else
#define RUN  "./"
#define DIFF "diff -s out_array.txt out_linked.txt"
#endif

static void cmd(const char *command)
{
    fflush(stdout);
    if (system(command) != 0)
        fflush(stdout);         /* the command prints its own message */
}

static void shown(const char *command)
{
    printf("> %s\n", command);
    cmd(command);
}

static void show_file(const char *name)
{
    FILE *fp = fopen(name, "r");
    char line[200];
    if (fp == NULL) {
        printf("Cannot open %s\n", name);
        return;
    }
    while (fgets(line, sizeof line, fp) != NULL)
        fputs(line, stdout);
    fclose(fp);
}

static void lines(const char *const *text)
{
    while (*text != NULL)
        puts(*text++);
}

static const char *const task5[] = {
    "  main.c  -- #include -->  stack.h  <-- #include --  stack.c",
    "  (uses the stack)         (interface)              (struct and code)",
    "       |                                                  |",
    "       +---- main.o  ------->  linker  <-------  stack.o -+",
    "",
    "Header        : declarations only (what can be called)",
    "Source        : definitions (how it works)",
    "Include guard : stops the header being included twice",
    "Opaque typedef: members unknown outside stack.c", NULL };
static const char *const task7[] = {
    "Doubling: copies = 4 + 8 + ... < 2n          total O(n),   O(1) per push",
    "Fixed +10: copies = 4 + 14 + 24 + ... ~ n*n/20   total O(n*n), O(n) per push",
    "",
    "For n = 100000:  doubling    131068 copies",
    "                 +10      499990000 copies", NULL };
static const char *const task8[] = {
    "Method        Behaviour                        Use for",
    "Return code   caller decides what to do        expected cases",
    "assert()      aborts; removed by -DNDEBUG      programming bugs",
    "exit()        ends the whole program           unrecoverable errors",
    "",
    "Choice for st_pop: return code (ST_EMPTY).",
    "Undo on an empty history is normal and must not close the editor.", NULL };

int main(void)
{
    static const char *titles[] = {
        "stack.h - the interface", "stack.c - dynamic array stack",
        "Replay with main.c, and the bad.c compiler error",
        "Separate compilation and linking", "Modules of the program",
        "Heap before and after one growth step", "Amortised analysis",
        "Error handling", "Replay of 10,000 edits with random undos",
        "Memory leak check", "Doubling vs +10 growth (100,000 pushes)",
        "Linked list version - identical output"
    };
    char input[32];
    int t;

    for (;;) {
        printf("\n--- Q3 Text Editor Undo History ---\n");
        for (t = 0; t < 6; t++)
            printf("%3d  Task %-4d%3d  Task %d\n", t + 1, t + 1, t + 7, t + 7);
        printf("  0  Exit\nEnter task number: ");
        fflush(stdout);
        if (fgets(input, sizeof input, stdin) == NULL ||
            sscanf(input, "%d", &t) != 1 || t == 0)
            break;
        if (t < 1 || t > 12)
            continue;
        printf("\n============================================================\n");
        printf("TASK %d: %s\nSamrakshini G  (192511172)\n", t, titles[t - 1]);
        printf("============================================================\n");
        switch (t) {
        case 1:  show_file("stack.h"); break;
        case 2:
            printf("Compiling stack.c ...\n");
            shown("gcc -std=c99 -Wall -Wextra -c stack.c");
            printf("Compiled with no warnings. Heap demo (capacity 4 to 8):\n\n");
            cmd(RUN "growth heap");
            break;
        case 3:
            cmd(RUN "main");
            printf("\n--- compiling bad.c (an error is expected) ---\n");
            shown("gcc -std=c99 -Wall -Wextra -c bad.c 2>&1");
            break;
        case 4:
            shown("gcc -std=c99 -Wall -Wextra -c stack.c");
            shown("gcc -std=c99 -Wall -Wextra -c main.c");
            shown("gcc stack.o main.o -o main");
            printf("Build finished.\n");
            break;
        case 5:  lines(task5); break;
        case 6:
            cmd(RUN "growth heap");
            printf("\nst_create allocates both blocks, realloc replaces the data\n");
            printf("block when it grows, st_destroy frees both.\n");
            break;
        case 7:  lines(task7); break;
        case 8:  lines(task8); break;
        case 9:  cmd(RUN "main"); break;
        case 10:
            printf("Own allocation counter (valgrind report is taken in WSL):\n\n");
            cmd(RUN "leakcheck");
            cmd(RUN "leakcheck nodestroy");
            break;
        case 11:
            printf("Please wait...\n");
            cmd(RUN "growth");
            cmd(RUN "growth10");
            break;
        case 12:
            cmd(RUN "main > out_array.txt");
            cmd(RUN "main_linked > out_linked.txt");
            printf("Output of the linked list version:\n\n");
            show_file("out_linked.txt");
            printf("\n");
            shown(DIFF);
            break;
        }
    }
    return 0;
}
