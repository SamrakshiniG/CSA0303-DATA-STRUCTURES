/* CSA03 Assignment 1, Question 4: Smart Campus Data
 * Samrakshini G, 192511172
 * Compile: gcc -std=c99 -Wall -Wextra q4.c -o q4
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#include <time.h>

#define B    8          /* buildings */
#define D    16         /* most departments */
#define LEN  24
#define RUNS 10

static char building[B][LEN];
static int  road[B][B];             /* adjacency matrix */
static char dept[D][LEN];
static int  parent[D];              /* parent-array tree */
static int  depts = 0;

typedef struct Node {
    int value;
    struct Node *next;
} Node;

static void *check(void *p)
{
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    return p;
}

static int find(char names[][LEN], int count, const char *name)
{
    for (int i = 0; i < count; i++)
        if (strcmp(names[i], name) == 0)
            return i;
    return -1;
}

static void load(void)
{
    FILE *fp = fopen("campus.txt", "r");
    char line[100], key[10], a[LEN], b[LEN];
    int count = 0;

    if (fp == NULL) {
        printf("Cannot open campus.txt\n");
        exit(1);
    }
    while (fgets(line, sizeof line, fp) != NULL) {
        int n = sscanf(line, "%9s %23s %23s", key, a, b);
        if (n >= 2 && strcmp(key, "BUILDING") == 0 && count < B) {
            strcpy(building[count++], a);
        } else if (n == 3 && strcmp(key, "ROAD") == 0) {
            int i = find(building, count, a), j = find(building, count, b);
            if (i >= 0 && j >= 0)
                road[i][j] = road[j][i] = 1;
        } else if (n == 3 && strcmp(key, "DEPT") == 0 && depts < D) {
            parent[depts] = find(dept, depts, b);       /* "-" gives -1 */
            strcpy(dept[depts++], a);
        }
    }
    fclose(fp);
    if (count != B) {
        printf("campus.txt must list %d buildings\n", B);
        exit(1);
    }
}

/* ---------- Task 1 ---------- */
#define SIGNED(t, lo, hi) printf("%-7s %4lu %22ld %22ld\n", #t, \
    (unsigned long)sizeof(t), (long)(lo), (long)(hi))
#define REAL(t, lo, hi) printf("%-7s %4lu %22g %22g\n", #t, \
    (unsigned long)sizeof(t), (double)(lo), (double)(hi))

static void task1(void)
{
    unsigned char c = UCHAR_MAX;
    unsigned int u = UINT_MAX;

    printf("%-7s %4s %22s %22s\n", "Type", "Size", "Minimum", "Maximum");
    SIGNED(char, CHAR_MIN, CHAR_MAX);
    SIGNED(short, SHRT_MIN, SHRT_MAX);
    SIGNED(int, INT_MIN, INT_MAX);
    SIGNED(long, LONG_MIN, LONG_MAX);
    REAL(float, -FLT_MAX, FLT_MAX);
    REAL(double, -DBL_MAX, DBL_MAX);
    printf("Smallest positive float %g, double %g\n", (double)FLT_MIN, DBL_MIN);
    printf("\nWrap-around:\n");
    printf("unsigned char %u", (unsigned)c);
    c++;
    printf(" + 1 = %u\n", (unsigned)c);
    printf("unsigned int  %u", u);
    u++;
    printf(" + 1 = %u\n", u);
}

/* ---------- Task 2 ---------- */
static void task2(void)
{
    Node *head = NULL, *tail = NULL;
    int stack[B], queue[B], top = 0, front = 0, rear = 0;

    printf("Array (index order):\n  ");
    for (int i = 0; i < B; i++)
        printf("%s ", building[i]);

    for (int i = 0; i < B; i++) {
        Node *n = check(malloc(sizeof *n));
        n->value = i;
        n->next = NULL;
        if (tail == NULL) head = n;
        else              tail->next = n;
        tail = n;
        stack[top++] = i;                   /* push */
        queue[rear++] = i;                  /* enqueue */
    }
    printf("\n\nLinked list (head to tail):\n  ");
    while (head != NULL) {
        Node *old = head;
        printf("%s -> ", building[head->value]);
        head = head->next;
        free(old);
    }
    printf("NULL\n\nStack (pop order, last in first out):\n  ");
    while (top > 0)
        printf("%s ", building[stack[--top]]);
    printf("\n\nQueue (dequeue order, first in first out):\n  ");
    while (front < rear)
        printf("%s ", building[queue[front++]]);
    printf("\n");
}

/* ---------- Task 3 ---------- */
static void task3(void)
{
    int who = find(building, B, "Library");
    int head = find(dept, depts, "Engineering");

    printf("Adjacency matrix:\n%-12s", "");
    for (int i = 0; i < B; i++)
        printf("%3d", i);
    printf("\n");
    for (int i = 0; i < B; i++) {
        printf("%d %-10s", i, building[i]);
        for (int j = 0; j < B; j++)
            printf("%3d", road[i][j]);
        printf("\n");
    }
    if (who >= 0) {
        printf("\nNeighbours of %s: ", building[who]);
        for (int j = 0; j < B; j++)
            if (road[who][j])
                printf("%s ", building[j]);
    }
    printf("\n\nParent-array tree:\n%-5s %-12s %s\n", "Index", "Department", "Parent");
    for (int i = 0; i < depts; i++)
        printf("%-5d %-12s %d\n", i, dept[i], parent[i]);
    if (head >= 0) {
        printf("\nChildren of %s: ", dept[head]);
        for (int i = 0; i < depts; i++)
            if (parent[i] == head)
                printf("%s ", dept[i]);
    }
    printf("\n");
}

/* ---------- Task 4 ---------- */
/* insert at pos in an array of n elements; returns elements shifted */
static long array_insert(int *a, int n, int pos, int value)
{
    long shifts = 0;
    for (int i = n; i > pos; i--) {
        a[i] = a[i - 1];
        shifts++;
    }
    a[pos] = value;
    return shifts;
}

/* insert at pos in a list; returns node hops from the head */
static long list_insert(Node **head, int pos, int value)
{
    Node *n = check(malloc(sizeof *n)), *p;
    long hops = 0;

    n->value = value;
    if (pos == 0) {
        n->next = *head;
        *head = n;
        return 0;
    }
    p = *head;
    for (int i = 0; i < pos - 1; i++) {
        p = p->next;
        hops++;
    }
    n->next = p->next;
    p->next = n;
    return hops;
}

static Node *make_list(int n)
{
    Node *head = NULL;
    for (int i = n - 1; i >= 0; i--)
        list_insert(&head, 0, i);
    return head;
}

static void free_list(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

static void count_row(int n, const char *where, int pos)
{
    int *a = check(malloc((size_t)(n + 1) * sizeof *a));
    Node *head = make_list(n);

    for (int i = 0; i < n; i++)
        a[i] = i;
    printf("%6d  %-7s %13ld %13ld\n", n, where,
           array_insert(a, n, pos, -1), list_insert(&head, pos, -1));
    free(a);
    free_list(head);
}

static void count_table(const int *sizes, int how_many)
{
    printf("%6s  %-7s %13s %13s\n", "n", "Where", "Array shifts", "List hops");
    for (int i = 0; i < how_many; i++) {
        int n = sizes[i];
        count_row(n, "front", 0);
        count_row(n, "middle", n / 2);
        count_row(n, "end", n);
    }
}

static void task4(void)
{
    const int n = 8;
    printf("Insertion into 8 elements:\n\n");
    count_table(&n, 1);
}

/* ---------- Tasks 5 to 8: written answers ---------- */
static void print_lines(const char *const *text)
{
    while (*text != NULL)
        puts(*text++);
}

static const char *const answer5[] = {
    "Data types",
    " |-- Primitive: char, int, float, double",
    " |-- Non-primitive",
    "      |-- Linear: array, linked list, stack, queue",
    "      |-- Non-linear: tree, graph",
    "",
    "ADT = what operations do (List, Stack, Queue, Tree, Graph);",
    "a data structure is the way an ADT is stored in memory.", NULL };
static const char *const answer6[] = {
    "Aspect        Linear                     Non-linear",
    "Relation      one before and one after   one-to-many / many-to-many",
    "Levels        single level               several levels or a network",
    "Traversal     one pass, one order        DFS, BFS, tree traversals",
    "Memory use    simple                     extra links or a matrix",
    "Typical use   lists, undo, waiting line  hierarchy, maps", NULL };
static const char *const answer7[] = {
    "Point               Static (array)          Dynamic (linked)",
    "Size                fixed                   grows and shrinks",
    "Access by index     O(1)                    O(n)",
    "Insert at front     O(n) shifts             O(1)",
    "Memory overhead     unused slots            one pointer per node", NULL };
static const char *const answer8[] = {
    "Undo history        Stack      latest action is undone first",
    "Bus-route map       Graph      stops joined in many directions",
    "Class hierarchy     Tree       one parent, many children",
    "Roll-number lookup  Sorted array   binary search in O(log n)",
    "Token system        Queue      first come, first served", NULL };

/* ---------- Task 9 ---------- */
static void task9(void)
{
    volatile unsigned char c = 255;
    volatile unsigned int u = UINT_MAX;
    volatile double d1 = 0.1, d2 = 0.2, d3 = 0.3, ds;
    volatile float f1 = 0.1f, f2 = 0.2f, f3 = 0.3f, fs;

    c = (unsigned char)(c + 1);
    u = u + 1;
    ds = d1 + d2;
    fs = f1 + f2;
    printf("unsigned char 255 + 1 = %u\n", (unsigned)c);
    printf("  8 bits hold 0..255, so 256 becomes 256 mod 256 = 0\n\n");
    printf("UINT_MAX + 1 = %u\n", u);
    printf("  unsigned arithmetic is modulo 2^32\n\n");
    printf("double: 0.1 + 0.2 == 0.3 is %s\n", ds == d3 ? "TRUE" : "FALSE");
    printf("  sum = %.17f   0.3 = %.17f\n", ds, d3);
    printf("float : 0.1 + 0.2 == 0.3 is %s\n", fs == f3 ? "TRUE" : "FALSE");
    printf("  sum = %.17f   0.3 = %.17f\n", (double)fs, (double)f3);
    printf("  0.1, 0.2 and 0.3 are not exact in binary; rounding decides\n");
}

static void task10(void)
{
    const int sizes[] = { 1000, 10000 };
    count_table(sizes, 2);
}

/* ---------- Task 11 ---------- */
static double time_traversal(const int *a, const Node *head, int n, int use_list)
{
    volatile long sink = 0;
    double total = 0;

    for (int run = 0; run < RUNS; run++) {
        long reps = 0;
        clock_t start = clock(), now;
        do {        /* repeat for 0.1 s because clock() is coarse */
            long sum = 0;
            if (use_list)
                for (const Node *p = head; p != NULL; p = p->next)
                    sum += p->value;
            else
                for (int i = 0; i < n; i++)
                    sum += a[i];
            sink += sum;
            reps++;
            now = clock();
        } while (now - start < CLOCKS_PER_SEC / 10);
        total += (double)(now - start) * 1000.0 / CLOCKS_PER_SEC / (double)reps;
    }
    return total / RUNS;
}

static void task11(void)
{
    const int sizes[] = { 100000, 1000000 };

    printf("Please wait...\n%10s %14s %14s\n", "Elements", "Array (ms)", "List (ms)");
    for (int s = 0; s < 2; s++) {
        int n = sizes[s];
        int *a = check(malloc((size_t)n * sizeof *a));
        Node *head = make_list(n);
        double ta, tl;

        for (int i = 0; i < n; i++)
            a[i] = i;
        ta = time_traversal(a, head, n, 0);
        tl = time_traversal(a, head, n, 1);
        printf("%10d %14.4f %14.4f\n", n, ta, tl);
        fflush(stdout);
        free(a);
        free_list(head);
    }
}

/* ---------- Task 12 ---------- */
static void task12(void)
{
    enum { V = 100, E = 300 };
    static int matrix[V][V];
    Node *list[V] = { NULL };
    long nodes = 0;
    int edges = 0;

    memset(matrix, 0, sizeof matrix);
    srand(1);
    while (edges < E) {                     /* 300 different edges */
        int i = rand() % V, j = rand() % V;
        if (i == j || matrix[i][j])
            continue;
        matrix[i][j] = matrix[j][i] = 1;
        list_insert(&list[i], 0, j);
        list_insert(&list[j], 0, i);
        edges++;
    }
    for (int i = 0; i < V; i++) {
        for (const Node *p = list[i]; p != NULL; p = p->next)
            nodes++;
        free_list(list[i]);
    }
    printf("V = %d, E = %d (undirected)\n", V, edges);
    printf("sizeof(int) = %lu, pointer = %lu, list node = %lu\n\n",
           (unsigned long)sizeof(int), (unsigned long)sizeof(Node *),
           (unsigned long)sizeof(Node));
    printf("Adjacency matrix: %d x %d x %lu = %lu bytes\n", V, V,
           (unsigned long)sizeof(int), (unsigned long)sizeof matrix);
    printf("Adjacency list  : heads %lu + %ld nodes x %lu = %lu bytes\n",
           (unsigned long)sizeof list, nodes, (unsigned long)sizeof(Node),
           (unsigned long)(sizeof list + (size_t)nodes * sizeof(Node)));
}

int main(void)
{
    static const char *titles[] = {
        "Sizes, limits and wrap-around", "Buildings in four linear structures",
        "Campus graph and department tree", "Insertion: shifts and hops",
        "Classification of data structures", "Linear vs non-linear",
        "Static vs dynamic storage", "Choosing a structure",
        "Overflow and floating point", "Shifts and hops for large n",
        "Traversal time: array vs linked list", "Adjacency matrix vs list"
    };
    char input[32];
    int t;

    load();
    for (;;) {
        printf("\n--- Q4 Smart Campus Data ---\n");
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
