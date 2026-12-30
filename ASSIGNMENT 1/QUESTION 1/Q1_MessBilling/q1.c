/* CSA03 Data Structures - Assignment 1, Question 1: Hostel Mess Billing
 * Name: Samrakshini G    Reg. No: 192511172
 * Compile: gcc -std=c99 -Wall -Wextra q1.c -o q1
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>

#define NAME_LEN     30
#define MAX_STUDENTS 500
#define RUNS         10

typedef struct {
    int    id;
    char   name[NAME_LEN];
    char   meal;              /* B, L or D */
    int    qty;
    double rate;
} MealRecord;

/* Array of structures that grows when full */
typedef struct {
    MealRecord *data;
    int count;
    int capacity;
} RecordList;

/* The same data as parallel arrays */
typedef struct {
    int    *ids;
    char  (*names)[NAME_LEN];
    char   *meals;
    int    *qty;
    double *rate;
    int     count;
} Parallel;

typedef struct {
    int    id;
    char   name[NAME_LEN];
    double total;
} Bill;

static void *check(void *p)
{
    if (p == NULL) {
        printf("Out of memory\n");
        exit(1);
    }
    return p;
}

static void title(const char *text)
{
    printf("\n============================================================\n");
    printf("%s\n", text);
    printf("Samrakshini G  (192511172)\n");
    printf("============================================================\n");
}

/* ---------- basic operations on the array of structures ---------- */

static void insert_record(RecordList *list, MealRecord r)
{
    if (list->count == list->capacity) {
        list->capacity = list->capacity ? list->capacity * 2 : 16;
        list->data = check(realloc(list->data,
                           (size_t)list->capacity * sizeof(MealRecord)));
    }
    list->data[list->count++] = r;
}

/* returns index of first record of this student, or -1 */
static int search_record(const RecordList *list, int id)
{
    for (int i = 0; i < list->count; i++)
        if (list->data[i].id == id)
            return i;
    return -1;
}

/* removes the record at index by shifting later records left */
static int delete_record(RecordList *list, int index)
{
    if (index < 0 || index >= list->count)
        return 0;
    for (int i = index; i < list->count - 1; i++)
        list->data[i] = list->data[i + 1];
    list->count--;
    return 1;
}

static void free_list(RecordList *list)
{
    free(list->data);
    list->data = NULL;
    list->count = list->capacity = 0;
}

/* ---------- Task 1: reading and validating ---------- */

/* converts text to a whole number; the full text must be a number */
static int to_int(const char *text, int *value)
{
    char *end;
    long v = strtol(text, &end, 10);
    if (end == text || *end != '\0' || v < -1000000000L || v > 1000000000L)
        return 0;
    *value = (int)v;
    return 1;
}

static int to_double(const char *text, double *value)
{
    char *end;
    *value = strtod(text, &end);
    return end != text && *end == '\0';
}

/* returns NULL if the line is good, otherwise the reason */
static const char *parse_line(const char *line, MealRecord *r)
{
    char f[5][100], extra[2];
    int id, qty;
    double rate;
    /* split the line into words; a good line has exactly five */
    int n = sscanf(line, "%99s %99s %99s %99s %99s %1s",
                   f[0], f[1], f[2], f[3], f[4], extra);

    if (n < 5)                          return "missing field";
    if (n > 5)                          return "extra text in line";
    if (!to_int(f[0], &id))             return "invalid ID";
    if (strlen(f[1]) >= NAME_LEN)       return "name longer than 29 characters";
    if (strlen(f[2]) != 1 || strchr("BLD", f[2][0]) == NULL)
                                        return "meal type must be B, L or D";
    if (!to_int(f[3], &qty))            return "quantity is not a whole number";
    if (!to_double(f[4], &rate))        return "invalid rate";
    if (qty < 0)                        return "negative quantity";
    if (rate < 0)                       return "negative rate";

    r->id = id;
    strcpy(r->name, f[1]);
    r->meal = f[2][0];
    r->qty = qty;
    r->rate = rate;
    return NULL;
}

/* returns 0 if the file cannot be opened */
static int read_file(const char *file, RecordList *list, int *rejected, int show)
{
    FILE *fp = fopen(file, "r");
    char line[256];
    int line_no = 0;

    *rejected = 0;
    if (fp == NULL) {
        printf("Cannot open %s\n", file);
        return 0;
    }
    while (fgets(line, sizeof line, fp) != NULL) {
        MealRecord r;
        const char *error;

        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        error = parse_line(line, &r);
        if (error == NULL) {
            insert_record(list, r);
        } else {
            (*rejected)++;
            if (show)
                printf("Line %d rejected (%s): %s\n", line_no, error, line);
        }
    }
    fclose(fp);
    return 1;
}

/* ---------- Task 2: data and information ---------- */

static void print_records(const RecordList *list)
{
    printf("\n%-6s %-20s %-5s %4s %8s\n", "ID", "Name", "Meal", "Qty", "Rate");
    printf("------------------------------------------------\n");
    for (int i = 0; i < list->count; i++) {
        const MealRecord *r = &list->data[i];
        printf("%-6d %-20s %-5c %4d %8.2f\n",
               r->id, r->name, r->meal, r->qty, r->rate);
    }
}

/* adds an amount to a student's bill; returns the new number of students */
static int add_to_bill(Bill *bills, int students, int id,
                       const char *name, double amount)
{
    int i;
    for (i = 0; i < students; i++)
        if (bills[i].id == id) {
            bills[i].total += amount;
            return students;
        }
    if (students == MAX_STUDENTS) {
        printf("Too many students\n");
        exit(1);
    }
    bills[i].id = id;
    strcpy(bills[i].name, name);
    bills[i].total = amount;
    return students + 1;
}

static int compute_bills(const RecordList *list, Bill *bills)
{
    int students = 0;
    for (int i = 0; i < list->count; i++) {
        const MealRecord *r = &list->data[i];
        students = add_to_bill(bills, students, r->id, r->name,
                               r->qty * r->rate);
    }
    return students;
}

static void print_bills(const Bill *bills, int students)
{
    int top = 0;

    if (students == 0) {
        printf("No valid records, so there are no bills.\n");
        return;
    }
    printf("\n%-6s %-20s %10s\n", "ID", "Name", "Total");
    printf("--------------------------------------\n");
    for (int i = 0; i < students; i++) {
        printf("%-6d %-20s %10.2f\n", bills[i].id, bills[i].name, bills[i].total);
        if (bills[i].total > bills[top].total)
            top = i;
    }
    printf("\nHighest bill: %s (ID %d), Rs %.2f\n",
           bills[top].name, bills[top].id, bills[top].total);
}

/* ---------- Task 3: parallel arrays ---------- */

static Parallel to_parallel(const RecordList *list)
{
    Parallel p;
    size_t n = list->count ? (size_t)list->count : 1;

    p.ids   = check(malloc(n * sizeof *p.ids));
    p.names = check(malloc(n * sizeof *p.names));
    p.meals = check(malloc(n * sizeof *p.meals));
    p.qty   = check(malloc(n * sizeof *p.qty));
    p.rate  = check(malloc(n * sizeof *p.rate));
    p.count = list->count;
    for (int i = 0; i < list->count; i++) {
        p.ids[i] = list->data[i].id;
        strcpy(p.names[i], list->data[i].name);
        p.meals[i] = list->data[i].meal;
        p.qty[i] = list->data[i].qty;
        p.rate[i] = list->data[i].rate;
    }
    return p;
}

static void free_parallel(Parallel *p)
{
    free(p->ids);
    free(p->names);
    free(p->meals);
    free(p->qty);
    free(p->rate);
}

static int compute_bills_parallel(const Parallel *p, Bill *bills)
{
    int students = 0;
    for (int i = 0; i < p->count; i++)
        students = add_to_bill(bills, students, p->ids[i], p->names[i],
                               p->qty[i] * p->rate[i]);
    return students;
}

/* bytes per record in the parallel layout (no padding between arrays) */
static size_t parallel_record_bytes(void)
{
    return sizeof(int) + NAME_LEN + sizeof(char) + sizeof(int) + sizeof(double);
}

/* ---------- random test data ---------- */

static MealRecord random_record(void)
{
    static const char meals[] = "BLD";
    static const double rates[] = { 30.0, 60.0, 50.0 };
    MealRecord r;
    int m = rand() % 3;

    memset(&r, 0, sizeof r);
    r.id = 1001 + rand() % 200;
    sprintf(r.name, "Student%d", r.id);
    r.meal = meals[m];
    r.qty = 1 + rand() % 3;
    r.rate = rates[m];
    return r;
}

static void generate_file(const char *file, int n)
{
    FILE *fp = fopen(file, "w");
    if (fp == NULL) {
        printf("Cannot create %s\n", file);
        return;
    }
    srand((unsigned)n);
    for (int i = 0; i < n; i++) {
        MealRecord r = random_record();
        fprintf(fp, "%d %s %c %d %.2f\n", r.id, r.name, r.meal, r.qty, r.rate);
    }
    fclose(fp);
}

/* ---------- menu actions ---------- */

static void task1(void)
{
    RecordList list = { NULL, 0, 0 };
    int rejected;

    title("TASK 1: Read mess.txt and report malformed lines");
    if (read_file("mess.txt", &list, &rejected, 1))
        printf("\nRecords read: %d\nLines rejected: %d\n", list.count, rejected);
    free_list(&list);
}

static void task2(void)
{
    static Bill bills[MAX_STUDENTS];
    RecordList list = { NULL, 0, 0 };
    int rejected;

    title("TASK 2: Raw records (data) and bills (information)");
    if (read_file("mess.txt", &list, &rejected, 0)) {
        print_records(&list);
        print_bills(bills, compute_bills(&list, bills));
    }
    free_list(&list);
}

static void task3(void)
{
    static Bill bills[MAX_STUDENTS];
    RecordList list = { NULL, 0, 0 };
    int rejected;

    title("TASK 3: Bill computation using parallel arrays");
    if (read_file("mess.txt", &list, &rejected, 0)) {
        Parallel p = to_parallel(&list);
        print_bills(bills, compute_bills_parallel(&p, bills));
        free_parallel(&p);
    }
    free_list(&list);
}

#define SIZE(t)   printf("sizeof(%-10s) = %lu\n", #t, (unsigned long)sizeof(t))
#define OFFSET(m) printf("offsetof(%-5s) = %2lu   size = %lu\n", #m, \
    (unsigned long)offsetof(MealRecord, m), \
    (unsigned long)sizeof(((MealRecord *)0)->m))

static void task4(void)
{
    title("TASK 4: sizeof and offsetof");
    SIZE(char);
    SIZE(int);
    SIZE(float);
    SIZE(double);
    SIZE(MealRecord);
    printf("\n");
    OFFSET(id);
    OFFSET(name);
    OFFSET(meal);
    OFFSET(qty);
    OFFSET(rate);
}

static void task5(void)
{
    title("TASK 5: Definitions with examples from the mess");
    printf("%-15s %-37s %s\n", "Term", "Definition", "Example");
    printf("%-15s %-37s %s\n", "Data", "Raw facts with no processing", "101 Arun B 1 30.00");
    printf("%-15s %-37s %s\n", "Data item", "A single unit of data (one field)", "qty = 1");
    printf("%-15s %-37s %s\n", "Data object", "A set of values of one kind", "meal type {B, L, D}");
    printf("%-15s %-37s %s\n", "Data structure", "Organisation of data plus operations", "MealRecord array");
    printf("%-15s %-37s %s\n", "Information", "Processed, meaningful data", "Arun: highest bill");
}

#define ROW(label, m) show_field(label, offsetof(MealRecord, m), \
    sizeof(((MealRecord *)0)->m))

static void show_field(const char *label, size_t start, size_t size)
{
    printf("| %-8s | bytes %2lu to %2lu | %2lu byte(s) |\n", label,
           (unsigned long)start, (unsigned long)(start + size - 1),
           (unsigned long)size);
}

static void show_padding(size_t from, size_t to)
{
    if (to > from)
        show_field("padding", from, to - from);
}

static void task6(void)
{
    size_t meal_end = offsetof(MealRecord, meal) + sizeof(char);
    size_t end = offsetof(MealRecord, rate) + sizeof(double);

    title("TASK 6: Memory layout of one MealRecord");
    ROW("id", id);
    ROW("name", name);
    ROW("meal", meal);
    show_padding(meal_end, offsetof(MealRecord, qty));
    ROW("qty", qty);
    ROW("rate", rate);
    show_padding(end, sizeof(MealRecord));
    printf("Total size = %lu bytes\n", (unsigned long)sizeof(MealRecord));
}

static void task7(void)
{
    title("TASK 7: Array of structures vs parallel arrays");
    printf("%-15s %-28s %s\n", "Point", "Array of structures", "Parallel arrays");
    printf("%-15s %-28s %s\n", "Access pattern", "One record kept together", "One field kept together");
    printf("%-15s %lu %-25s %lu %s\n", "Memory use",
           (unsigned long)sizeof(MealRecord), "bytes per record",
           (unsigned long)parallel_record_bytes(), "bytes per record");
    printf("%-15s %-28s %s\n", "Code clarity", "Clear: one variable", "Same index in five arrays");
}

static void task8(void)
{
    RecordList list = { NULL, 0, 0 };
    MealRecord r = { 999, "Demo", 'L', 1, 60.0 };
    int rejected, at;

    title("TASK 8: Insert, search and delete on the record array");
    if (!read_file("mess.txt", &list, &rejected, 0))
        return;
    printf("Records at start          : %d\n", list.count);
    insert_record(&list, r);
    printf("After inserting ID 999    : %d\n", list.count);
    at = search_record(&list, 999);
    printf("Search ID 999             : found at index %d\n", at);
    delete_record(&list, at);
    printf("After deleting that record: %d\n", list.count);
    printf("Search ID 999 again       : %d (-1 means not found)\n",
           search_record(&list, 999));
    free_list(&list);
}

static void task9(void)
{
    const char *files[] = { "mess.txt", "mess1000.txt", "mess10000.txt" };

    generate_file(files[1], 1000);
    generate_file(files[2], 10000);
    title("TASK 9: Records, rejected lines and memory used");
    printf("%-15s %8s %9s %12s %14s\n",
           "File", "Read", "Rejected", "AoS bytes", "Parallel bytes");
    for (int i = 0; i < 3; i++) {
        RecordList list = { NULL, 0, 0 };
        int rejected;
        if (read_file(files[i], &list, &rejected, 0))
            printf("%-15s %8d %9d %12lu %14lu\n", files[i], list.count, rejected,
                   (unsigned long)list.count * sizeof(MealRecord),
                   (unsigned long)(list.count * parallel_record_bytes()));
        free_list(&list);
    }
}

static void task10(void)
{
    static Bill bills[MAX_STUDENTS];
    const char *files[] = { "test_empty.txt", "test_missing.txt",
        "test_qty0.txt", "test_negrate.txt", "test_longname.txt" };
    const char *cases[] = { "Empty file", "Missing field", "Quantity 0",
        "Negative rate", "40-character name" };

    title("TASK 10: Test cases");
    for (int i = 0; i < 5; i++) {
        RecordList list = { NULL, 0, 0 };
        int rejected;

        printf("\n--- Case %d: %s (%s) ---\n", i + 1, cases[i], files[i]);
        if (read_file(files[i], &list, &rejected, 1)) {
            printf("Records read: %d, rejected: %d\n", list.count, rejected);
            print_bills(bills, compute_bills(&list, bills));
        }
        free_list(&list);
    }
}

/* average time of one bill computation in microseconds.
 * The work is repeated for at least 0.1 s per run because clock() is coarse. */
static double time_layout(const RecordList *list, const Parallel *p, int parallel)
{
    static Bill bills[MAX_STUDENTS];
    volatile double sink = 0;
    double sum = 0;

    for (int run = 0; run < RUNS; run++) {
        long reps = 0;
        clock_t start = clock(), now;
        do {
            int s = parallel ? compute_bills_parallel(p, bills)
                             : compute_bills(list, bills);
            sink += bills[s - 1].total;
            reps++;
            now = clock();
        } while (now - start < CLOCKS_PER_SEC / 10);
        sum += (double)(now - start) / CLOCKS_PER_SEC / (double)reps;
    }
    return sum / RUNS * 1e6;
}

static void task11(void)
{
    const int sizes[] = { 1000, 10000, 100000 };

    title("TASK 11: Timing of bill computation (average of 10 runs)");
    printf("Please wait about 10 seconds...\n\n");
    printf("%10s %18s %18s\n", "Records", "AoS (us)", "Parallel (us)");
    for (int i = 0; i < 3; i++) {
        RecordList list = { NULL, 0, 0 };
        Parallel p;
        double a, b;

        srand((unsigned)sizes[i]);
        for (int k = 0; k < sizes[i]; k++)
            insert_record(&list, random_record());
        p = to_parallel(&list);
        a = time_layout(&list, &p, 0);
        b = time_layout(&list, &p, 1);
        printf("%10d %18.2f %18.2f\n", sizes[i], a, b);
        fflush(stdout);
        free_parallel(&p);
        free_list(&list);
    }
}

/* Task 12: the same members in three other orders */
typedef struct { char meal; int id; double rate; char name[NAME_LEN]; int qty; } OrderA;
typedef struct { double rate; int id; int qty; char name[NAME_LEN]; char meal; } OrderB;
typedef struct { char name[NAME_LEN]; double rate; char meal; int id; int qty; } OrderC;

static void show_order(const char *order, size_t size)
{
    size_t used = parallel_record_bytes();   /* total size of the members */
    printf("%-35s %6lu %8lu\n", order, (unsigned long)size,
           (unsigned long)(size - used));
}

static void task12(void)
{
    title("TASK 12: Reordering the members");
    printf("%-35s %6s %8s\n", "Member order", "sizeof", "Padding");
    show_order("Original: id,name,meal,qty,rate", sizeof(MealRecord));
    show_order("A: meal,id,rate,name,qty", sizeof(OrderA));
    show_order("B: rate,id,qty,name,meal", sizeof(OrderB));
    show_order("C: name,rate,meal,id,qty", sizeof(OrderC));
    printf("\nLeast padding: order B (largest types first), equal to the original.\n");
}

int main(void)
{
    char input[32];
    int choice;

    for (;;) {
        printf("\n--- Q1 Hostel Mess Billing ---\n");
        printf(" 1  Task 1   (read file)       8  Task 8  (insert/search/delete)\n");
        printf(" 2  Task 2   (records, bills)  9  Task 9  (file sizes)\n");
        printf(" 3  Task 3   (parallel arrays) 10 Task 10 (test cases)\n");
        printf(" 4  Task 4   (sizeof/offsetof) 11 Task 11 (timing)\n");
        printf(" 5  Task 5   (definitions)     12 Task 12 (reordering)\n");
        printf(" 6  Task 6   (memory layout)\n");
        printf(" 7  Task 7   (comparison)      0  Exit\n");
        printf("Enter task number: ");
        fflush(stdout);

        if (fgets(input, sizeof input, stdin) == NULL ||
            sscanf(input, "%d", &choice) != 1 || choice == 0)
            break;
        switch (choice) {
        case 1:  task1();  break;
        case 2:  task2();  break;
        case 3:  task3();  break;
        case 4:  task4();  break;
        case 5:  task5();  break;
        case 6:  task6();  break;
        case 7:  task7();  break;
        case 8:  task8();  break;
        case 9:  task9();  break;
        case 10: task10(); break;
        case 11: task11(); break;
        case 12: task12(); break;
        default: printf("Enter a number from 0 to 12.\n");
        }
    }
    return 0;
}
