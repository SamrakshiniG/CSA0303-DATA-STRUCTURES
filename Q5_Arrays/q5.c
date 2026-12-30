/* CSA03 Assignment 1, Question 5: Cinema seats and sparse fault grid
 * Samrakshini G, 192511172
 * Compile: gcc -std=c99 -Wall -Wextra q5.c -o q5
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define MAX  20000
#define RUNS 5

typedef struct { int row, col, value; } Triple;
typedef struct { int rows, cols, count; Triple *t; } Sparse;

static void *check(void *p)
{
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    return p;
}

/* ---------- 1-D array operations (Task 1) ---------- */
/* each returns the number of element moves, or -1 for a bad position */
static int insert_at(int *a, int *n, int pos, int value)
{
    int shifts = 0;
    if (pos < 0 || pos > *n || *n >= MAX)
        return -1;
    for (int i = *n; i > pos; i--) {
        a[i] = a[i - 1];
        shifts++;
    }
    a[pos] = value;
    (*n)++;
    return shifts;
}

static int delete_at(int *a, int *n, int pos)
{
    int shifts = 0;
    if (pos < 0 || pos >= *n)
        return -1;
    for (int i = pos; i < *n - 1; i++) {
        a[i] = a[i + 1];
        shifts++;
    }
    (*n)--;
    return shifts;
}

static int linear_search(const int *a, int n, int key)
{
    for (int i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}

static int reverse(int *a, int n)
{
    int swaps = 0;
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
        swaps++;
    }
    return swaps;
}

static void print_array(const int *a, int n)
{
    printf("  [ ");
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("]  (n = %d)\n", n);
}

static void task1(void)
{
    static int a[MAX];
    int n = 0, x, moves;
    FILE *fp = fopen("waiting.txt", "r");

    if (fp == NULL) {
        printf("Cannot open waiting.txt\n");
        return;
    }
    while (n < MAX && fscanf(fp, "%d", &x) == 1)
        a[n++] = x;
    fclose(fp);
    printf("Waiting list from waiting.txt:\n");
    print_array(a, n);
    moves = insert_at(a, &n, 2, 99);
    printf("Insert 99 at position 2   : shifts = %d\n", moves);
    print_array(a, n);
    moves = delete_at(a, &n, 4);
    printf("Delete at position 4      : shifts = %d\n", moves);
    print_array(a, n);
    printf("Linear search for 31      : index %d\n", linear_search(a, n, 31));
    printf("Linear search for 100     : index %d (not found)\n",
           linear_search(a, n, 100));
    moves = reverse(a, n);
    printf("In-place reversal         : swaps = %d\n", moves);
    print_array(a, n);
}

/* ---------- Task 2 ---------- */
static void print_matrix(const int *m, int rows, int cols)
{
    for (int i = 0; i < rows; i++) {
        printf("  ");
        for (int j = 0; j < cols; j++)
            printf("%3d", m[i * cols + j]);
        printf("\n");
    }
}

static void task2(void)
{
    FILE *fp = fopen("seats.txt", "r");
    int r, c, *m, *tr;

    if (fp == NULL || fscanf(fp, "%d %d", &r, &c) != 2 || r <= 0 || c <= 0) {
        printf("Cannot read seats.txt\n");
        if (fp) fclose(fp);
        return;
    }
    m = check(malloc((size_t)r * c * sizeof *m));
    tr = check(malloc((size_t)r * c * sizeof *tr));
    for (int i = 0; i < r * c; i++)
        if (fscanf(fp, "%d", &m[i]) != 1 || (m[i] != 0 && m[i] != 1)) {
            printf("Bad seat value in seats.txt\n");
            fclose(fp);
            free(m);
            free(tr);
            return;
        }
    fclose(fp);
    printf("Seats (%d x %d), 1 = booked:\n", r, c);
    print_matrix(m, r, c);
    for (int i = 0; i < r; i++) {
        int sum = 0;
        for (int j = 0; j < c; j++)
            sum += m[i * c + j];
        printf("Row %d total: %d\n", i, sum);
    }
    for (int j = 0; j < c; j++) {
        int sum = 0;
        for (int i = 0; i < r; i++)
            sum += m[i * c + j];
        printf("Column %d total: %d\n", j, sum);
    }
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            tr[j * r + i] = m[i * c + j];
    printf("Transpose (%d x %d):\n", c, r);
    print_matrix(tr, c, r);
    free(m);
    free(tr);
}

/* ---------- Task 3: address formulas ---------- */
static uintptr_t loc_row(uintptr_t base, int i, int j,
                         int lb1, int lb2, int ub2, size_t w)
{
    int cols = ub2 - lb2 + 1;
    return base + (uintptr_t)((i - lb1) * cols + (j - lb2)) * w;
}

static uintptr_t loc_col(uintptr_t base, int i, int j,
                         int lb1, int ub1, int lb2, size_t w)
{
    int rows = ub1 - lb1 + 1;
    return base + (uintptr_t)((j - lb2) * rows + (i - lb1)) * w;
}

static void task3(void)
{
    static int a[5][6];     /* A[-2..2][3..8] stored row by row */
    static int b[6][5];     /* the same A stored column by column */
    int cells[][2] = { { -2, 3 }, { -1, 5 }, { 0, 8 }, { 2, 3 }, { 2, 8 } };

    printf("A[-2..2][3..8], int elements\n\n");
    printf("%-9s %-12s %-12s %-6s %-12s %-12s %s\n", "Cell", "loc_row",
           "&a[..]", "Match", "loc_col", "&b[..]", "Match");
    for (int k = 0; k < 5; k++) {
        int i = cells[k][0], j = cells[k][1];
        uintptr_t r = loc_row((uintptr_t)a, i, j, -2, 3, 8, sizeof(int));
        uintptr_t c = loc_col((uintptr_t)b, i, j, -2, 2, 3, sizeof(int));
        uintptr_t pr = (uintptr_t)&a[i + 2][j - 3];
        uintptr_t pc = (uintptr_t)&b[j - 3][i + 2];
        printf("[%2d][%2d]  %-12lu %-12lu %-6s %-12lu %-12lu %s\n", i, j,
               (unsigned long)r, (unsigned long)pr, r == pr ? "yes" : "NO",
               (unsigned long)c, (unsigned long)pc, c == pc ? "yes" : "NO");
    }
}

/* ---------- sparse matrix (Task 4) ---------- */
static Sparse to_sparse(const int *full, int rows, int cols)
{
    Sparse s = { rows, cols, 0, NULL };
    int k = 0;
    for (int i = 0; i < rows * cols; i++)
        if (full[i] != 0)
            s.count++;
    s.t = check(malloc((size_t)(s.count ? s.count : 1) * sizeof *s.t));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (full[i * cols + j] != 0) {
                s.t[k].row = i;
                s.t[k].col = j;
                s.t[k].value = full[i * cols + j];
                k++;
            }
    return s;
}

static int *to_full(const Sparse *s)
{
    int *m = check(calloc((size_t)s->rows * s->cols, sizeof *m));
    for (int k = 0; k < s->count; k++)
        m[s->t[k].row * s->cols + s->t[k].col] = s->t[k].value;
    return m;
}

/* fast transpose: O(cols + count) */
static Sparse transpose(const Sparse *s)
{
    Sparse r = { s->cols, s->rows, s->count, NULL };
    int *next = check(calloc((size_t)s->cols + 1, sizeof *next));

    r.t = check(malloc((size_t)(s->count ? s->count : 1) * sizeof *r.t));
    for (int k = 0; k < s->count; k++)
        next[s->t[k].col + 1]++;            /* entries per column */
    for (int c = 1; c <= s->cols; c++)
        next[c] += next[c - 1];             /* where each column starts */
    for (int k = 0; k < s->count; k++) {
        int at = next[s->t[k].col]++;
        r.t[at].row = s->t[k].col;
        r.t[at].col = s->t[k].row;
        r.t[at].value = s->t[k].value;
    }
    free(next);
    return r;
}

static void task4(void)
{
    FILE *fp = fopen("grid.txt", "r");
    int rows, cols, i, j, v, *full, *back;
    Sparse s, tr, again;

    if (fp == NULL || fscanf(fp, "%d %d", &rows, &cols) != 2 ||
        rows < 10 || cols < 10) {
        printf("Cannot read grid.txt\n");
        if (fp) fclose(fp);
        return;
    }
    full = check(calloc((size_t)rows * cols, sizeof *full));
    while (fscanf(fp, "%d %d %d", &i, &j, &v) == 3)
        if (i >= 0 && i < rows && j >= 0 && j < cols)
            full[i * cols + j] = v;
        else
            printf("Ignored cell outside the grid: %d %d\n", i, j);
    fclose(fp);

    s = to_sparse(full, rows, cols);
    tr = transpose(&s);
    back = to_full(&s);
    again = to_sparse(back, rows, cols);

    printf("Grid %d x %d with %d non-zeros\n\n", rows, cols, s.count);
    printf("%-17s | %s\n", "Triplet form", "Transpose");
    printf("%4s %4s %5s   | %4s %4s %5s\n", "row", "col", "value",
           "row", "col", "value");
    for (int k = 0; k < s.count; k++)
        printf("%4d %4d %5d   | %4d %4d %5d\n", s.t[k].row, s.t[k].col,
               s.t[k].value, tr.t[k].row, tr.t[k].col, tr.t[k].value);
    printf("\nConverted back to the full matrix (top-left 10 x 10 shown):\n");
    for (i = 0; i < 10; i++) {
        printf("  ");
        for (j = 0; j < 10; j++)
            printf("%2d", back[i * cols + j]);
        printf("\n");
    }
    printf("Full matrix equals the original: %s (%d non-zeros)\n",
           memcmp(full, back, (size_t)rows * cols * sizeof *full) == 0
               ? "yes" : "NO", again.count);
    free(full);
    free(back);
    free(s.t);
    free(tr.t);
    free(again.t);
}

/* ---------- Tasks 5 to 8 ---------- */
static void print_lines(const char *const *text)
{
    while (*text != NULL)
        puts(*text++);
}

static const char *const answer5[] = {
    "B = base address, w = element size, lb = lower bound",
    "1-D          : Loc(A[i])    = B + (i - lb) * w",
    "Row-major    : Loc(A[i][j]) = B + ((i - lb1) * cols + (j - lb2)) * w",
    "Column-major : Loc(A[i][j]) = B + ((j - lb2) * rows + (i - lb1)) * w",
    "where rows = ub1 - lb1 + 1 and cols = ub2 - lb2 + 1", "",
    "The two differ when (i-lb1)*cols + (j-lb2) != (j-lb2)*rows + (i-lb1),",
    "for example every interior cell of a 2-D array with 2+ rows and columns.",
    "They agree at the first cell, the last cell, and in one-row or",
    "one-column arrays.", NULL };

static void task6(void)
{
    unsigned long r = (unsigned long)loc_row(1000, 2, 7, -5, 3, 20, 4);
    unsigned long c = (unsigned long)loc_col(1000, 2, 7, -5, 10, 3, 4);

    printf("(a) A[-5..10][3..20], base 1000, w = 4, find A[2][7]\n");
    printf("    rows = 16, cols = 18, i - lb1 = 7, j - lb2 = 4\n");
    printf("    Row-major    : 1000 + (7*18 + 4)*4 = %lu\n", r);
    printf("    Column-major : 1000 + (4*16 + 7)*4 = %lu\n\n", c);
    printf("(b) A[0..3][0..4][0..5], row-major, base 500, w = 2, find A[2][3][4]\n");
    printf("    500 + (2*5*6 + 3*6 + 4)*2 = %d\n", 500 + (2 * 5 * 6 + 3 * 6 + 4) * 2);
}

static const char *const answer7[] = {
    "Operation     Best   Average     Worst",
    "Insertion     0      n/2         n",
    "Deletion      0      (n-1)/2     n-1", "",
    "Insert at position p shifts n - p elements (p = 0..n).",
    "Delete at position p shifts n - 1 - p elements (p = 0..n-1).",
    "Best case: at the end. Worst case: at the front.", NULL };
static const char *const answer8[] = {
    "Full matrix : m * n * sizeof(int)",
    "Triplet     : 3 * t * sizeof(int)",
    "Triplet is smaller when 3t < mn, that is t < mn/3", "",
    "For 100 x 100: t < 3333.3",
    "Triplet saves memory up to 3333 non-zeros (33.33%).", NULL };

/* ---------- Task 9 ---------- */
static void task9(void)
{
    static int a[6][8];     /* lower bounds 1 */

    srand(7);
    printf("6 x 8 int array A[1..6][1..8], row-major\n\n");
    printf("%-8s %16s %16s %s\n", "Cell", "Computed offset", "Actual offset", "Match");
    for (int k = 0; k < 10; k++) {
        int i = 1 + rand() % 6, j = 1 + rand() % 8;
        long computed = (long)loc_row(0, i, j, 1, 1, 8, sizeof(int));
        long actual = (long)((char *)&a[i - 1][j - 1] - (char *)a);
        printf("[%d][%d]   %16ld %16ld %s\n", i, j, computed, actual,
               computed == actual ? "yes" : "NO");
    }
}

/* ---------- Task 10 ---------- */
static void task10(void)
{
    static int a[MAX];
    const int sizes[] = { 1000, 10000 };
    const char *where[] = { "index 0", "middle", "end" };

    printf("%7s  %-8s %8s %14s\n", "n", "Position", "Shifts", "Formula n - p");
    for (int s = 0; s < 2; s++)
        for (int k = 0; k < 3; k++) {
            int n = sizes[s], count = n;
            int pos = k == 0 ? 0 : k == 1 ? n / 2 : n;
            printf("%7d  %-8s %8d %14d\n", n, where[k],
                   insert_at(a, &count, pos, 1), n - pos);
        }
}

/* ---------- Task 11 ---------- */
static void task11(void)
{
    enum { SIDE = 4096 };
    int *m = check(malloc((size_t)SIDE * SIDE * sizeof *m));
    double total[2] = { 0, 0 };
    volatile long sink = 0;

    for (long i = 0; i < (long)SIDE * SIDE; i++)
        m[i] = 1;
    printf("4096 x 4096 int array\n%5s %14s %18s\n", "Run", "Row order (ms)",
           "Column order (ms)");
    for (int run = 1; run <= RUNS; run++) {
        double ms[2];
        for (int order = 0; order < 2; order++) {
            long sum = 0;
            clock_t start = clock();
            if (order == 0) {
                for (int i = 0; i < SIDE; i++)
                    for (int j = 0; j < SIDE; j++)
                        sum += m[(size_t)i * SIDE + j];
            } else {
                for (int j = 0; j < SIDE; j++)
                    for (int i = 0; i < SIDE; i++)
                        sum += m[(size_t)i * SIDE + j];
            }
            ms[order] = (double)(clock() - start) * 1000.0 / CLOCKS_PER_SEC;
            total[order] += ms[order];
            sink += sum;
        }
        printf("%5d %14.1f %18.1f\n", run, ms[0], ms[1]);
        fflush(stdout);
    }
    printf("%5s %14.1f %18.1f\n", "Mean", total[0] / RUNS, total[1] / RUNS);
    free(m);
}

/* ---------- Task 12 ---------- */
static void full_transpose(const int *a, int *out, int side)
{
    for (int i = 0; i < side; i++)
        for (int j = 0; j < side; j++)
            out[j * side + i] = a[i * side + j];
}

/* average microseconds per transpose, repeated for at least 0.2 s */
static double time_transpose(const int *full, int *out, const Sparse *s)
{
    long reps = 0;
    volatile long sink = 0;
    clock_t start = clock(), now;

    do {
        if (s == NULL) {
            full_transpose(full, out, 100);
            sink += out[0];
        } else {
            Sparse r = transpose(s);
            sink += r.t[0].row;
            free(r.t);
        }
        reps++;
        now = clock();
    } while (now - start < CLOCKS_PER_SEC / 5);
    return (double)(now - start) * 1e6 / CLOCKS_PER_SEC / (double)reps;
}

static void task12(void)
{
    static int full[100 * 100], out[100 * 100];
    const int percent[] = { 1, 5, 10, 30, 40 };

    printf("100 x 100 grid\n%4s %6s %11s %11s %10s %10s\n", "%", "t",
           "Full bytes", "Trip bytes", "Full us", "Trip us");
    srand(3);
    for (int p = 0; p < 5; p++) {
        int want = percent[p] * 100, have = 0;
        Sparse s;
        unsigned long fb = sizeof full, tb;

        memset(full, 0, sizeof full);
        while (have < want) {
            int at = rand() % 10000;
            if (full[at] == 0) {
                full[at] = 1;
                have++;
            }
        }
        s = to_sparse(full, 100, 100);
        tb = (unsigned long)s.count * sizeof(Triple);
        printf("%4d %6d %11lu %11lu %10.2f %10.2f%s\n", percent[p], s.count,
               fb, tb, time_transpose(full, out, NULL),
               time_transpose(full, out, &s),
               tb > fb ? "  <- triplet larger" : "");
        free(s.t);
    }
    printf("\nBreak-even: 3t = 10000, t = 3333 (about 33.3%% non-zeros)\n");
}

int main(void)
{
    static const char *titles[] = {
        "1-D array operations", "Seat matrix: totals and transpose",
        "Address functions loc_row and loc_col", "Sparse matrix in triplet form",
        "Address formulas", "Addresses solved by hand",
        "Shifts: best, average and worst case", "When is triplet storage smaller?",
        "Computed offset vs pointer offset", "Insertion shifts for large n",
        "Row order vs column order traversal", "Full vs triplet: bytes and time"
    };
    char input[32];
    int t;

    for (;;) {
        printf("\n--- Q5 Arrays: Cinema Seats and Fault Grid ---\n");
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
