/* Reads ops.txt and uses only the interface in queue.h */
#include <stdio.h>
#include <string.h>
#include "queue.h"

static void print_index(int i)
{
    if (i < 0) printf("%6s", "-");
    else       printf("%6d", i);
}

int main(void)
{
    FILE *fp = fopen("ops.txt", "r");
    Queue *q = q_create(N);
    char line[64], cmd[16], result[32], command[32];
    int token, out, fields;

    if (fp == NULL || q == NULL) {
        printf("Cannot open ops.txt or create the queue\n");
        return 1;
    }
    printf("Implementation: %s (capacity %d)\n", q_name(), N);
    printf("%-9s %-11s%6s%6s%6s\n", "Command", "Result", "front", "rear", "size");

    while (fgets(line, sizeof line, fp) != NULL) {
        fields = sscanf(line, "%15s %d", cmd, &token);
        if (fields < 1)
            continue;
        strcpy(command, cmd);

        if (strcmp(cmd, "ENQ") == 0 && fields == 2) {
            sprintf(command, "ENQ %d", token);
            strcpy(result, q_enqueue(q, token) == Q_OK ? "added" : "FULL");
        } else if (strcmp(cmd, "DEQ") == 0) {
            if (q_dequeue(q, &out) == Q_OK) sprintf(result, "called %d", out);
            else                            strcpy(result, "EMPTY");
        } else if (strcmp(cmd, "FRONT") == 0) {
            if (q_front(q, &out) == Q_OK)   sprintf(result, "front %d", out);
            else                            strcpy(result, "EMPTY");
        } else if (strcmp(cmd, "SIZE") == 0) {
            sprintf(result, "size %d", q_size(q));
        } else {
            strcpy(result, "bad command");
        }
        printf("%-9s %-11s", command, result);
        print_index(q_front_index(q));
        print_index(q_rear_index(q));
        printf("%6d\n", q_size(q));
    }
    fclose(fp);
    q_destroy(q);
    return 0;
}
