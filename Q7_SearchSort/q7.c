/* CSA03 Assignment 1, Question 7: Search and sort performance
 * Samrakshini G, 192511172
 * Compile: gcc -std=c99 -Wall -Wextra q7.c -o q7 -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SEED 2026u
#define RUNS 5

typedef struct { unsigned long comps, swaps; } Count;
typedef void (*Sorter)(int *, int, Count *);

static int trace = 0;               /* 1 = print each pass (Task 6) */

static void *check(void *p)
{
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    return p;
}

static void print_first(const int *a, int n)
{
    for (int i = 0; i < n && i < 10; i++)
        printf("%d ", a[i]);
    printf("%s\n", n > 10 ? "..." : "");
}

/* ---------- searching ---------- */
static int linear_search(const int *a, int n, int key, unsigned long *comps)
{
    for (int i = 0; i < n; i++) {
        (*comps)++;
        if (a[i] == key)
            return i;
    }
    return -1;
}

static int binary_iter(const int *a, int n, int key, unsigned long *comps)
{
    int low = 0, high = n - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        (*comps)++;                     /* one three-way comparison */
        if (a[mid] == key)     return mid;
        else if (a[mid] < key) low = mid + 1;
        else                   high = mid - 1;
    }
    return -1;
}

static int binary_rec(const int *a, int low, int high, int key,
                      unsigned long *comps)
{
    if (low > high)
        return -1;
    int mid = low + (high - low) / 2;
    (*comps)++;
    if (a[mid] == key) return mid;
    if (a[mid] < key)  return binary_rec(a, mid + 1, high, key, comps);
    return binary_rec(a, low, mid - 1, key, comps);
}

/* ---------- sorting ---------- */
static void swap(int *x, int *y)
{
    int t = *x;
    *x = *y;
    *y = t;
}

static void show_pass(const char *label, int k, const int *a, int n,
                      const Count *c)
{
    printf("  %s %d: ", label, k);
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("  (comparisons %lu, moves %lu)\n", c->comps, c->swaps);
}

static void bubble_sort(int *a, int n, Count *c)
{
    for (int pass = 0; pass < n - 1; pass++) {
        int swapped = 0;
        for (int i = 0; i < n - 1 - pass; i++) {
            c->comps++;
            if (a[i] > a[i + 1]) {
                swap(&a[i], &a[i + 1]);
                c->swaps++;
                swapped = 1;
            }
        }
        if (trace)
            show_pass("Pass", pass + 1, a, n, c);
        if (!swapped)                   /* early exit */
            break;
    }
}

static void selection_sort(int *a, int n, Count *c)
{
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            c->comps++;
            if (a[j] < a[min])
                min = j;
        }
        if (min != i) {
            swap(&a[i], &a[min]);
            c->swaps++;
        }
    }
}

/* for insertion sort "swaps" counts element shifts */
static void insertion_sort(int *a, int n, Count *c)
{
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            c->comps++;
            if (a[j] <= key)
                break;
            a[j + 1] = a[j];
            c->swaps++;
            j--;
        }
        a[j + 1] = key;
        if (trace)
            show_pass("Step", i, a, n, c);
    }
}

/* ---------- Task 3: data sets ---------- */
static unsigned next_random(unsigned *state)
{
    *state = *state * 1103515245u + 12345u;     /* same on every computer */
    return *state >> 8;
}

/* type: 0 random, 1 sorted, 2 reversed. Values are 0..n-1 */
static int *gen_array(int type, int n, unsigned seed)
{
    int *a = check(malloc((size_t)n * sizeof *a));
    for (int i = 0; i < n; i++)
        a[i] = type == 2 ? n - 1 - i : i;
    if (type == 0)
        for (int i = n - 1; i > 0; i--)
            swap(&a[i], &a[next_random(&seed) % (unsigned)(i + 1)]);
    return a;
}

static const char *types[] = { "random", "sorted", "reversed" };
static const char *names[] = { "Bubble", "Selection", "Insertion" };
static Sorter sorts[] = { bubble_sort, selection_sort, insertion_sort };

/* ---------- Task 4: timing harness ---------- */
/* mean time in ms of 5 runs after discarding the run farthest from the median */
static double time_sort(Sorter sort, const int *data, int n, Count *count,
                        int show)
{
    int *work = check(malloc((size_t)n * sizeof *work));
    double run[RUNS], sorted[RUNS], sum = 0;
    int worst = 0;

    for (int r = 0; r < RUNS; r++) {
        long reps = 0;
        clock_t start = clock(), now;
        do {        /* short sorts are repeated for at least 0.1 s */
            memcpy(work, data, (size_t)n * sizeof *work);
            count->comps = count->swaps = 0;
            sort(work, n, count);
            reps++;
            now = clock();
        } while (now - start < CLOCKS_PER_SEC / 10);
        run[r] = (double)(now - start) * 1000.0 / CLOCKS_PER_SEC / (double)reps;
    }
    memcpy(sorted, run, sizeof run);
    for (int i = 0; i < RUNS - 1; i++)
        for (int j = i + 1; j < RUNS; j++)
            if (sorted[j] < sorted[i]) {
                double t = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = t;
            }
    for (int r = 1; r < RUNS; r++)
        if (fabs(run[r] - sorted[RUNS / 2]) > fabs(run[worst] - sorted[RUNS / 2]))
            worst = r;
    for (int r = 0; r < RUNS; r++) {
        if (show)
            printf("  Run %d: %10.3f ms%s\n", r + 1, run[r],
                   r == worst ? "   <- discarded (outlier)" : "");
        if (r != worst)
            sum += run[r];
    }
    free(work);
    return sum / (RUNS - 1);
}

/* ---------- results of Task 9 ---------- */
typedef struct {
    int n, type, sort;
    unsigned long comps, swaps;
    double ms;
} Row;

static int read_results(Row *rows)
{
    FILE *fp = fopen("results.csv", "r");
    char line[120];
    int count = 0;

    if (fp != NULL) {
        while (count < 18 && fgets(line, sizeof line, fp) != NULL) {
            Row *r = &rows[count];
            if (sscanf(line, "%d,%d,%d,%lu,%lu,%lf", &r->n, &r->type, &r->sort,
                       &r->comps, &r->swaps, &r->ms) == 6)
                count++;
        }
        fclose(fp);
    }
    if (count < 18)
        printf("Run Task 9 first: it creates results.csv\n");
    return count == 18;
}

/* ---------- menu actions ---------- */
static void task1(void)
{
    const int n = 100000;
    int *a = gen_array(1, n, SEED);
    const int keys[] = { 0, 4321, 50000, 99999, 100000 };

    printf("Sorted array of %d values 0..%d\n\n", n, n - 1);
    printf("%7s %18s %18s %18s\n", "Key", "Linear pos/comps",
           "Binary iter", "Binary recursive");
    for (int k = 0; k < 5; k++) {
        unsigned long c1 = 0, c2 = 0, c3 = 0;
        int p1 = linear_search(a, n, keys[k], &c1);
        int p2 = binary_iter(a, n, keys[k], &c2);
        int p3 = binary_rec(a, 0, n - 1, keys[k], &c3);
        printf("%7d %9d /%7lu %9d /%7lu %9d /%7lu\n",
               keys[k], p1, c1, p2, c2, p3, c3);
    }
    printf("\nPosition -1 means not found.\n");
    free(a);
}

static void task2(void)
{
    const int n = 10000;
    int *data = gen_array(0, n, SEED);

    printf("Input (random, n = %d): ", n);
    print_first(data, n);
    for (int s = 0; s < 3; s++) {
        int *a = gen_array(0, n, SEED);
        Count c = { 0, 0 };
        sorts[s](a, n, &c);
        printf("\n%s sort\n  result     : ", names[s]);
        print_first(a, n);
        printf("  comparisons: %lu\n  %s: %lu\n", c.comps,
               s == 2 ? "shifts     " : "swaps      ", c.swaps);
        free(a);
    }
    free(data);
}

static void task3(void)
{
    const int sizes[] = { 10000, 50000 };

    printf("gen_array(type, n, seed) with seed %u\n\n", SEED);
    for (int s = 0; s < 2; s++)
        for (int t = 0; t < 3; t++) {
            char file[64];
            int n = sizes[s], *a = gen_array(t, n, SEED);
            FILE *fp;

            sprintf(file, "data_%s_%d.txt", types[t], n);
            fp = fopen(file, "w");
            if (fp != NULL) {
                for (int i = 0; i < n; i++)
                    fprintf(fp, "%d\n", a[i]);
                fclose(fp);
                printf("%-24s saved, first values: ", file);
                print_first(a, n);
            }
            free(a);
        }
}

static void task4(void)
{
    int *a = gen_array(0, 10000, SEED);
    Count c;
    double mean;

    printf("Insertion sort, random, n = 10000\n");
    mean = time_sort(insertion_sort, a, 10000, &c, 1);
    printf("Mean of the other 4 runs: %.3f ms\n", mean);
    free(a);
}

static void print_lines(const char *const *text)
{
    while (*text != NULL)
        puts(*text++);
}

static const char *const answer5[] = {
    "Algorithm   Best               Average      Worst",
    "Linear      O(1) key first     O(n)         O(n) last/absent",
    "Binary      O(1) key middle    O(log n)     O(log n)",
    "Bubble      O(n) sorted        O(n^2)       O(n^2) reversed",
    "Selection   O(n^2) any input   O(n^2)       O(n^2)",
    "Insertion   O(n) sorted        O(n^2)       O(n^2) reversed", NULL };

static void task6(void)
{
    const int input[] = { 29, 10, 14, 37, 13 };
    int a[5];
    Count c = { 0, 0 };

    trace = 1;
    printf("Array: 29 10 14 37 13\n\nBubble sort\n");
    memcpy(a, input, sizeof a);
    bubble_sort(a, 5, &c);
    printf("\nInsertion sort\n");
    memcpy(a, input, sizeof a);
    c.comps = c.swaps = 0;
    insertion_sort(a, 5, &c);
    trace = 0;
}

static const char *const answer7[] = {
    "O(g)     upper bound : f(n) <= c*g(n) for n >= n0",
    "Omega(g) lower bound : f(n) >= c*g(n) for n >= n0",
    "Theta(g) tight bound : both O(g) and Omega(g)", "",
    "Example, insertion sort: worst Theta(n^2), best Theta(n),",
    "so over all inputs it is O(n^2) and Omega(n).", NULL };
static const char *const answer8[] = {
    "Nearly sorted data -> Insertion sort: close to O(n).",
    "Very small arrays  -> Insertion sort: little overhead.",
    "Swaps are costly   -> Selection sort: at most n-1 swaps.", NULL };

static void task9(void)
{
    const int sizes[] = { 10000, 50000 };
    FILE *fp = fopen("results.csv", "w");

    printf("This takes a few minutes. Please wait for the last row.\n\n");
    printf("%6s %-9s %-10s %12s %12s %12s\n", "n", "Input", "Sort",
           "Comparisons", "Swaps/shifts", "Mean ms");
    for (int s = 0; s < 2; s++)
        for (int t = 0; t < 3; t++)
            for (int k = 0; k < 3; k++) {
                int n = sizes[s], *a = gen_array(t, n, SEED);
                Count c;
                double ms = time_sort(sorts[k], a, n, &c, 0);
                printf("%6d %-9s %-10s %12lu %12lu %12.3f\n", n, types[t],
                       names[k], c.comps, c.swaps, ms);
                fflush(stdout);
                if (fp != NULL)
                    fprintf(fp, "%d,%d,%d,%lu,%lu,%.6f\n", n, t, k,
                            c.comps, c.swaps, ms);
                free(a);
            }
    if (fp != NULL)
        fclose(fp);
    printf("\nSaved to results.csv\n");
}

/* writes graph.html (bar chart, log scale) and shows a text version */
static void task10(void)
{
    static const char *colour[] = { "#4472c4", "#ed7d31", "#70ad47" };
    Row r[18];
    FILE *fp;

    if (!read_results(r))
        return;
    printf("Mean time on a log scale (each # = a quarter power of ten)\n\n");
    for (int i = 0; i < 18; i++) {
        int bars = (int)((log10(r[i].ms) + 2) * 4);
        if (i % 3 == 0)
            printf("n = %d, %s\n", r[i].n, types[r[i].type]);
        printf("  %-10s %10.3f ms |", names[r[i].sort], r[i].ms);
        for (int k = 0; k < bars; k++)
            putchar('#');
        printf("\n");
    }
    fp = fopen("graph.html", "w");
    if (fp == NULL)
        return;
    fprintf(fp, "<html><body style='font-family:Times New Roman'>\n"
            "<svg width='960' height='520' font-size='14'>\n"
            "<text x='480' y='24' text-anchor='middle' font-size='18'>"
            "Sorting time (ms, log scale) - Samrakshini G, 192511172</text>\n");
    for (int p = -2; p <= 5; p++) {             /* grid lines 0.01 .. 100000 */
        int y = 440 - (p + 2) * 55;
        fprintf(fp, "<line x1='70' y1='%d' x2='940' y2='%d' stroke='#ccc'/>"
                "<text x='64' y='%d' text-anchor='end'>%g</text>\n",
                y, y, y + 5, pow(10, p));
    }
    for (int i = 0; i < 18; i++) {
        int group = i / 3, x = 85 + group * 145 + r[i].sort * 38;
        double h = (log10(r[i].ms) + 2) * 55;
        if (h < 1)
            h = 1;
        fprintf(fp, "<rect x='%d' y='%.1f' width='36' height='%.1f' fill='%s'/>\n",
                x, 440 - h, h, colour[r[i].sort]);
        if (r[i].sort == 0)
            fprintf(fp, "<text x='%d' y='460' text-anchor='middle'>%s</text>"
                    "<text x='%d' y='478' text-anchor='middle'>n = %d</text>\n",
                    x + 56, types[r[i].type], x + 56, r[i].n);
    }
    for (int k = 0; k < 3; k++)
        fprintf(fp, "<rect x='%d' y='495' width='14' height='14' fill='%s'/>"
                "<text x='%d' y='507'>%s</text>\n", 340 + k * 110, colour[k],
                360 + k * 110, names[k]);
    fprintf(fp, "</svg></body></html>\n");
    fclose(fp);
    printf("\nGraph saved as graph.html\n");
#ifdef _WIN32
    system("start graph.html");
#endif
}

static void task11(void)
{
    const int n = 100000, keys = 1000;
    int *a = gen_array(1, n, SEED);
    static int key[1000];
    unsigned state = SEED;
    volatile long sink = 0;

    for (int i = 0; i < keys; i++)
        key[i] = (int)(next_random(&state) % (unsigned)n);
    printf("100000 sorted elements, 1000 random keys\n\n");
    printf("%-8s %22s %18s\n", "Search", "Average comparisons", "Time per key (us)");
    for (int s = 0; s < 2; s++) {
        unsigned long comps = 0;
        long reps = 0;
        clock_t start, now;

        for (int i = 0; i < keys; i++)
            sink += s == 0 ? linear_search(a, n, key[i], &comps)
                           : binary_iter(a, n, key[i], &comps);
        start = clock();
        do {
            unsigned long dummy = 0;
            for (int i = 0; i < keys; i++)
                sink += s == 0 ? linear_search(a, n, key[i], &dummy)
                               : binary_iter(a, n, key[i], &dummy);
            reps++;
            now = clock();
        } while (now - start < CLOCKS_PER_SEC / 2);
        printf("%-8s %22.1f %18.4f\n", s == 0 ? "Linear" : "Binary",
               (double)comps / keys,
               (double)(now - start) * 1e6 / CLOCKS_PER_SEC / (double)reps / keys);
    }
    free(a);
}

static void task12(void)
{
    Row r[18];

    if (!read_results(r))
        return;
    printf("Growth when n goes from 10000 to 50000 (5 times)\n\n");
    printf("%-9s %-10s %12s %11s %8s\n", "Input", "Sort", "Comparisons",
           "Time ratio", "Theory");
    for (int i = 0; i < 9; i++) {
        /* bubble and insertion are linear on sorted input */
        int linear = r[i].type == 1 && r[i].sort != 1;
        printf("%-9s %-10s %12.2f %11.2f %8d\n", types[r[i].type],
               names[r[i].sort], (double)r[i + 9].comps / (double)r[i].comps,
               r[i + 9].ms / r[i].ms, linear ? 5 : 25);
    }
}

int main(void)
{
    static const char *titles[] = {
        "Linear and binary search", "Bubble, selection and insertion sort",
        "Generating the data sets", "Timing harness",
        "Best, average and worst cases", "Hand trace of bubble and insertion",
        "O, Omega and Theta", "Which algorithm to prefer",
        "Comparisons, swaps and time", "Graph of the timings",
        "Linear vs binary search", "Measured vs theoretical growth"
    };
    char input[32];
    int t;

    for (;;) {
        printf("\n--- Q7 Search and Sort Performance ---\n");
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
        case 1:  task1(); break;
        case 2:  task2(); break;
        case 3:  task3(); break;
        case 4:  task4(); break;
        case 5:  print_lines(answer5); break;
        case 6:  task6(); break;
        case 7:  print_lines(answer7); break;
        case 8:  print_lines(answer8); break;
        case 9:  task9(); break;
        case 10: task10(); break;
        case 11: task11(); break;
        case 12: task12(); break;
        }
    }
    return 0;
}
