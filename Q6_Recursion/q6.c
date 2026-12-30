/* CSA03 Assignment 1, Question 6: Recursion
 * Samrakshini G, 192511172
 * Compile: gcc -std=c99 -Wall -Wextra q6.c -o q6
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

typedef uint64_t u64;

static u64 calls;               /* global call counter */
static u64 memo[94];
static long moves;
static int show_moves;

/* converts a 64-bit number to text (works on every Windows gcc) */
static const char *num(u64 v)
{
    static char buf[8][24];
    static int k = 0;
    char *p;

    k = (k + 1) % 8;
    p = buf[k] + 23;
    *p = '\0';
    do {
        *--p = (char)('0' + v % 10);
        v /= 10;
    } while (v != 0);
    return p;
}

/* ---------- Task 1: recursion ---------- */
static u64 fact(int n)
{
    calls++;
    if (n <= 1)                         /* base case */
        return 1;
    return (u64)n * fact(n - 1);        /* recursive case */
}

static u64 fib(int n)
{
    calls++;
    if (n <= 1)
        return (u64)n;
    return fib(n - 1) + fib(n - 2);
}

/* ---------- Task 2 ---------- */
static void hanoi(int n, char from, char to, char aux)
{
    if (n == 0)
        return;
    hanoi(n - 1, from, aux, to);
    moves++;
    if (show_moves)
        printf("  Move %2ld: disk %d from %c to %c\n", moves, n, from, to);
    hanoi(n - 1, aux, to, from);
}

/* ---------- Task 3: iteration ---------- */
static u64 fact_iter(int n)
{
    u64 r = 1;
    for (int i = 2; i <= n; i++)
        r *= (u64)i;
    return r;
}

static u64 fib_iter(int n)
{
    u64 a = 0, b = 1;
    for (int i = 0; i < n; i++) {
        u64 next = a + b;
        a = b;
        b = next;
    }
    return a;
}

/* ---------- Task 4: memoisation ---------- */
static u64 fib_memo_rec(int n)
{
    calls++;
    if (n <= 1)
        return (u64)n;
    if (memo[n] == 0)
        memo[n] = fib_memo_rec(n - 1) + fib_memo_rec(n - 2);
    return memo[n];
}

static u64 fib_memo(int n)
{
    memset(memo, 0, sizeof memo);
    return fib_memo_rec(n);
}

/* ---------- menu actions ---------- */
static void task1(void)
{
    const int n[] = { 1, 5, 10, 20 };

    printf("%4s %22s %7s %14s %7s\n", "n", "fact(n)", "calls", "fib(n)", "calls");
    for (int i = 0; i < 4; i++) {
        u64 f, fc, g;
        calls = 0;
        f = fact(n[i]);
        fc = calls;
        calls = 0;
        g = fib(n[i]);
        printf("%4d %22s %7s %14s %7s\n", n[i], num(f), num(fc), num(g), num(calls));
    }
}

static void task2(void)
{
    moves = 0;
    show_moves = 1;
    printf("Towers of Hanoi with 3 disks (A to C using B):\n");
    hanoi(3, 'A', 'C', 'B');
    printf("Total moves = %ld\n", moves);
}

static void task3(void)
{
    printf("%3s %20s %20s %6s %8s %8s %6s\n", "n", "fact recursive",
           "fact iterative", "same", "fib rec", "fib iter", "same");
    for (int n = 0; n <= 20; n++) {
        u64 a = fact(n), b = fact_iter(n), c = fib(n), d = fib_iter(n);
        printf("%3d %20s %20s %6s %8s %8s %6s\n", n, num(a), num(b),
               a == b ? "yes" : "NO", num(c), num(d), c == d ? "yes" : "NO");
    }
}

static void task4(void)
{
    printf("%4s %14s %14s %12s %12s\n", "n", "fib memo", "fib iter",
           "memo calls", "plain calls");
    for (int n = 5; n <= 30; n += 5) {
        u64 m, mc;
        calls = 0;
        m = fib_memo(n);
        mc = calls;
        calls = 0;
        fib(n);
        printf("%4d %14s %14s %12s %12s\n", n, num(m), num(fib_iter(n)),
               num(mc), num(calls));
    }
}

static void print_lines(const char *const *text)
{
    while (*text != NULL)
        puts(*text++);
}

static const char *const answer5[] = {
    "Function   Recurrence                   Solution",
    "fact(n)    T(n) = T(n-1) + c            O(n)",
    "fib(n)     T(n) = T(n-1) + T(n-2) + c   O(phi^n), phi = 1.618",
    "Hanoi(n)   T(n) = 2T(n-1) + 1           2^n - 1 = O(2^n)", NULL };
static const char *const answer6[] = {
    "Recursion tree of fib(5): 15 calls",
    "",
    "                      f5",
    "              /                \\",
    "            f4                  f3",
    "         /      \\             /    \\",
    "       f3        f2         f2      f1",
    "      /  \\      /  \\       /  \\",
    "    f2    f1   f1   f0    f1   f0",
    "   /  \\",
    "  f1   f0",
    "",
    "Stack for fact(4)          Unwinding",
    "  fact(1)  base: return 1  -> 1",
    "  fact(2)  2 * fact(1)     -> 2",
    "  fact(3)  3 * fact(2)     -> 6",
    "  fact(4)  4 * fact(3)     -> 24", NULL };

static u64 fact_tail(int n, u64 acc)
{
    if (n <= 1)
        return acc;
    return fact_tail(n - 1, acc * (u64)n);      /* nothing left to do after */
}

static void task7(void)
{
    printf("Tail recursion: the recursive call is the last operation.\n\n");
    printf("static u64 fact_tail(int n, u64 acc)\n{\n");
    printf("    if (n <= 1)\n        return acc;\n");
    printf("    return fact_tail(n - 1, acc * n);\n}\n\n");
    printf("fact_tail(10, 1) = %s\n", num(fact_tail(10, 1)));
    printf("fact(10)         = %s\n\n", num(fact(10)));
    printf("C does not require a compiler to reuse the stack frame.\n");
}

static const char *const answer8[] = {
    "Aspect        Recursion                  Iteration",
    "Readability   close to the definition    needs explicit variables",
    "Stack usage   one frame per call, O(n)   O(1)",
    "Speed         function call overhead     usually faster",
    "Risk          stack overflow             infinite loop", NULL };

/* time in ms of one call, repeated for at least 0.2 s */
static double time_ms(u64 (*f)(int), int n)
{
    volatile u64 sink = 0;
    long reps = 0;
    clock_t start = clock(), now;

    do {
        sink += f(n);
        reps++;
        now = clock();
    } while (now - start < CLOCKS_PER_SEC / 5);
    return (double)(now - start) * 1000.0 / CLOCKS_PER_SEC / (double)reps;
}

static void task9(void)
{
    printf("%4s %12s %14s %14s %12s %14s\n", "n", "fib(n)", "rec calls",
           "rec time (ms)", "iter calls", "iter time (ms)");
    for (int n = 10; n <= 40; n += 10) {
        u64 value, c;
        double tr, ti;
        calls = 0;
        value = fib(n);
        c = calls;
        tr = time_ms(fib, n);
        ti = time_ms(fib_iter, n);
        printf("%4d %12s %14s %14.6f %12d %14.6f\n", n, num(value), num(c),
               tr, 1, ti);
        fflush(stdout);
    }
}

static void task10(void)
{
    const int n[] = { 3, 10, 20 };

    printf("%4s %10s %10s %7s %14s\n", "n", "Moves", "2^n - 1", "Match",
           "Time (ms)");
    show_moves = 0;
    for (int i = 0; i < 3; i++) {
        long expected = (1L << n[i]) - 1, reps = 0;
        clock_t start = clock(), now;
        do {
            moves = 0;
            hanoi(n[i], 'A', 'C', 'B');
            reps++;
            now = clock();
        } while (now - start < CLOCKS_PER_SEC / 5);
        printf("%4d %10ld %10ld %7s %14.6f\n", n[i], moves, expected,
               moves == expected ? "yes" : "NO",
               (double)(now - start) * 1000.0 / CLOCKS_PER_SEC / (double)reps);
    }
}

static void task12(void)
{
    printf("%4s %12s %11s %14s %14s\n", "n", "plain calls", "memo calls",
           "plain (ms)", "memo (ms)");
    for (int n = 10; n <= 40; n += 10) {
        u64 pc, mc;
        double tp, tm;
        calls = 0;
        fib(n);
        pc = calls;
        calls = 0;
        fib_memo(n);
        mc = calls;
        tp = time_ms(fib, n);
        tm = time_ms(fib_memo, n);
        printf("%4d %12s %11s %14.6f %14.6f\n", n, num(pc), num(mc), tp, tm);
        fflush(stdout);
    }
    printf("\nMemoisation computes each fib(k) once: 2n-1 calls, O(n).\n");
}

int main(void)
{
    static const char *titles[] = {
        "Recursive factorial and Fibonacci", "Towers of Hanoi",
        "Iterative versions and verification", "Memoised Fibonacci",
        "Recurrence relations", "Recursion tree and activation records",
        "Tail recursion", "Recursion vs iteration",
        "fib: recursive vs iterative", "Hanoi moves and time",
        "Recursion depth limit", "Memoised vs plain Fibonacci"
    };
    char input[32];
    int t;

    for (;;) {
        printf("\n--- Q6 Recursion ---\n");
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
        case 6:  print_lines(answer6); break;
        case 7:  task7(); break;
        case 8:  print_lines(answer8); break;
        case 9:  printf("Please wait...\n"); task9(); break;
        case 10: task10(); break;
        case 11:
            printf("Running depth.exe until the stack overflows (crash expected)\n");
            fflush(stdout);
#ifdef _WIN32
            system(".\\depth");
#else
            system("./depth");
#endif
            printf("\nThe program stopped: stack overflow.\n");
            printf("Limit = between the last depth shown and that depth + 2000.\n");
            break;
        case 12: printf("Please wait...\n"); task12(); break;
        }
    }
    return 0;
}
