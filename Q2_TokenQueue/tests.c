/* Axiom checks, test cases, timing and memory (through queue.h only) */
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "queue.h"

#define RUNS 5

static void check(const char *axiom, int ok)
{
    printf("  %-48s %s\n", axiom, ok ? "PASS" : "FAIL");
}

static void axioms(void)
{
    Queue *q = q_create(N);
    int x = 0;

    printf("%s:\n", q_name());
    check("A1 IsEmpty(Create()) = true", q_is_empty(q));
    q_enqueue(q, 7);
    check("A2 IsEmpty(Enqueue(Create(),7)) = false", !q_is_empty(q));
    check("A3 Front(Enqueue(Create(),7)) = 7",
          q_front(q, &x) == Q_OK && x == 7);
    q_enqueue(q, 8);
    check("A4 Front(Enqueue(Enqueue(Create(),7),8)) = 7",
          q_front(q, &x) == Q_OK && x == 7);
    q_destroy(q);
}

static void state(const Queue *q, const char *what, const char *result)
{
    printf("  %-10s %-10s", what, result);
    if (q_front_index(q) >= 0 || q_rear_index(q) >= 0)
        printf(" front=%d rear=%d", q_front_index(q), q_rear_index(q));
    printf(" size=%d\n", q_size(q));
}

static void enq(Queue *q, int token)
{
    char what[20];
    sprintf(what, "ENQ %d", token);
    state(q, what, q_enqueue(q, token) == Q_OK ? "added" : "FULL");
}

static void deq(Queue *q)
{
    char result[20] = "EMPTY";
    int x;
    if (q_dequeue(q, &x) == Q_OK)
        sprintf(result, "called %d", x);
    state(q, "DEQ", result);
}

static void cases(void)
{
    Queue *q = q_create(3);
    int i, cap, x;

    printf("%s:\n", q_name());
    printf(" 1) Dequeue on an empty queue\n");
    printf("  DEQ        %s\n", q_dequeue(q, &x) == Q_EMPTY ? "EMPTY" : "ok");
    printf(" 2) Enqueue on a full queue (capacity 3)\n");
    for (i = 1; i <= 3; i++)
        q_enqueue(q, i);
    printf("  ENQ 4      %s\n", q_enqueue(q, 4) == Q_FULL ? "FULL" : "added");
    printf(" 3) Wrap-around after 3 dequeues\n");
    for (i = 0; i < 3; i++)
        q_dequeue(q, &x);
    enq(q, 10);
    enq(q, 11);
    deq(q);
    q_destroy(q);
    for (cap = 1; cap <= 2; cap++) {
        printf(" %d) Capacity %d\n", cap + 3, cap);
        q = q_create(cap);
        for (i = 1; i <= cap + 1; i++)
            enq(q, 100 + i);
        for (i = 1; i <= cap + 1; i++)
            deq(q);
        q_destroy(q);
    }
}

/* mean time in ms to do 'pairs' enqueue-dequeue pairs */
static void timing(void)
{
    const long sizes[] = { 100000L, 1000000L };
    int s, run;

    for (s = 0; s < 2; s++) {
        double sum = 0;
        for (run = 0; run < RUNS; run++) {
            Queue *q = q_create(N);
            long i, reps = 0;
            int x = 0;
            clock_t start = clock(), now;
            do {    /* repeat for 0.2 s because clock() is coarse */
                for (i = 0; i < sizes[s]; i++) {
                    q_enqueue(q, (int)i);
                    q_dequeue(q, &x);
                }
                reps++;
                now = clock();
            } while (now - start < CLOCKS_PER_SEC / 5);
            sum += (double)(now - start) * 1000.0 / CLOCKS_PER_SEC / (double)reps;
            q_destroy(q);
        }
        printf("%-16s %10ld pairs   mean %10.3f ms\n",
               q_name(), sizes[s], sum / RUNS);
        fflush(stdout);
    }
}

static void memory(void)
{
    Queue *q = q_create(1000);
    int i;
    size_t empty, full;

    empty = q_bytes(q);
    for (i = 0; i < 1000; i++)
        q_enqueue(q, i);
    full = q_bytes(q);
    printf("%-16s empty %5lu bytes, 1000 tokens %5lu bytes\n",
           q_name(), (unsigned long)empty, (unsigned long)full);
    q_destroy(q);
}

int main(int argc, char **argv)
{
    const char *mode = argc > 1 ? argv[1] : "";

    if (strcmp(mode, "axioms") == 0)      axioms();
    else if (strcmp(mode, "cases") == 0)  cases();
    else if (strcmp(mode, "time") == 0)   timing();
    else if (strcmp(mode, "memory") == 0) {
        printf("sizeof(int) = %lu, sizeof(pointer) = %lu\n",
               (unsigned long)sizeof(int), (unsigned long)sizeof(void *));
        memory();
    }
    else printf("Usage: tests axioms|cases|time|memory\n");
    return 0;
}
