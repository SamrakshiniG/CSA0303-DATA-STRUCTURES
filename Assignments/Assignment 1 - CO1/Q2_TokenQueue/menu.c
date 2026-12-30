/* Menu that shows the output of each task of Question 2 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define RUN ".\\"
#else
#define RUN "./"
#endif

static void run(const char *program)
{
    char command[128];
    sprintf(command, RUN "%s", program);
    fflush(stdout);
    if (system(command) != 0)
        printf("Could not run %s\n", program);
}

static void both(const char *mode)
{
    char command[64];
    sprintf(command, "tests_array %s", mode);
    run(command);
    printf("\n");
    sprintf(command, "tests_linked %s", mode);
    run(command);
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

static void side_by_side(void)
{
    FILE *a, *b;
    char left[100], right[100];

    run("driver_array > out_array.txt");
    run("driver_linked > out_linked.txt");
    a = fopen("out_array.txt", "r");
    b = fopen("out_linked.txt", "r");
    if (a == NULL || b == NULL) {
        printf("Output files are missing\n");
    } else {
        while (fgets(left, sizeof left, a) && fgets(right, sizeof right, b)) {
            left[strcspn(left, "\r\n")] = '\0';
            right[strcspn(right, "\r\n")] = '\0';
            printf("%-40s | %s\n", left, right);
        }
    }
    if (a) fclose(a);
    if (b) fclose(b);
}

static void comparison(void)
{
    printf("%-20s %-26s %s\n", "Point", "Circular array", "Linked list");
    printf("%-20s %-26s %s\n", "Capacity limit", "Fixed array of N slots", "Grows node by node");
    printf("%-20s %-26s %s\n", "Memory per element", "one int", "one int + one pointer");
    printf("%-20s %-26s %s\n", "Time per operation", "O(1)", "O(1) with malloc/free");
    printf("%-20s %-26s %s\n", "Failure mode", "FULL when N are waiting", "FULL at N or no memory");
}

static void abstraction(void)
{
    printf("Changed   : the implementation file, chosen by -DUSE_LINKED\n");
    printf("Unchanged : driver.c, queue.h, ops.txt and every function call\n");
    printf("Abstraction        : the driver depends on what the queue does\n");
    printf("Information hiding : struct Queue is defined only in the .c files\n");
}

int main(void)
{
    static const char *titles[] = {
        "Queue ADT specification", "Circular array queue",
        "Linked list queue", "Driver: switching the implementation",
        "Queue axioms checked against the code", "Trace of the circular queue",
        "Comparison of implementations", "What changed and what stayed the same",
        "Both outputs side by side", "Test cases",
        "Timing (mean of 5 runs)", "Memory for 1000 waiting tokens"
    };
    char input[32];
    int t;

    for (;;) {
        printf("\n--- Q2 Hospital OPD Token Queue ---\n");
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
        case 1:  show_file("queue_spec.txt"); break;
        case 2:  run("driver_array"); break;
        case 3:  run("driver_linked"); break;
        case 4:
            printf("Array : gcc driver.c queue_impl.c -o driver_array\n");
            printf("Linked: gcc -DUSE_LINKED driver.c queue_impl.c -o driver_linked\n\n");
            run("driver_array");
            printf("\n");
            run("driver_linked");
            break;
        case 5:  both("axioms"); break;
        case 6:  run("driver_array"); break;
        case 7:  comparison(); break;
        case 8:  abstraction(); break;
        case 9:  side_by_side(); break;
        case 10: both("cases"); break;
        case 11: printf("Please wait...\n"); both("time"); break;
        case 12: both("memory"); break;
        }
    }
    return 0;
}
