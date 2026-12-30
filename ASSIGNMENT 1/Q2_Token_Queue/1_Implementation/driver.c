/* Task 4: driver. Add -DUSE_LIST for the list version */
#include <stdio.h>
#include <string.h>
#include "queue.h"

void runOps(void)
{
    struct Queue q;
    char cmd[10];
    int x;
    FILE *fp = fopen("ops.txt", "r");
    if (fp == NULL) {
        printf("Cannot open ops.txt\n");
        return;
    }
    create(&q);
    while (fscanf(fp, "%9s", cmd) == 1) {
        if (strcmp(cmd, "ENQ") == 0 && fscanf(fp, "%d", &x) == 1) {
            if (enqueue(&q, x))
                printf("ENQ %d", x);
            else
                printf("ENQ %d failed (full)", x);
        } else if (strcmp(cmd, "DEQ") == 0) {
            if (dequeue(&q, &x))
                printf("DEQ -> %d", x);
            else
                printf("DEQ failed (empty)");
        } else if (strcmp(cmd, "FRONT") == 0) {
            if (front(&q, &x))
                printf("FRONT -> %d", x);
            else
                printf("FRONT failed (empty)");
        } else if (strcmp(cmd, "SIZE") == 0) {
            printf("SIZE -> %d", size(&q));
        }
        printf(" | front=%d rear=%d size=%d\n", q.front, q.rear, q.size);
    }
    while (dequeue(&q, &x))
        ;
    fclose(fp);
}

int main(void)
{
    runOps();
    return 0;
}
