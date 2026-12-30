/* Q2 complete. Array version by default, -DUSE_LIST for linked list */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef N
#define N 5
#endif

#ifdef USE_LIST
struct Node {
    int token;
    struct Node *next;
};
struct Queue {
    struct Node *head, *tail;
    int front, rear, size;
};
#else
struct Queue {
    int item[N];
    int front, rear, size;
};
#endif

void create(struct Queue *q);
int isEmpty(struct Queue *q);
int isFull(struct Queue *q);
int size(struct Queue *q);
int enqueue(struct Queue *q, int x);   /* 1 = done, 0 = failed */
int dequeue(struct Queue *q, int *x);
int front(struct Queue *q, int *x);

#ifndef USE_LIST

void create(struct Queue *q)
{
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

int isEmpty(struct Queue *q) { return q->size == 0; }
int isFull(struct Queue *q)  { return q->size == N; }
int size(struct Queue *q)    { return q->size; }

int enqueue(struct Queue *q, int x)
{
    if (isFull(q))
        return 0;
    q->rear = (q->rear + 1) % N;
    q->item[q->rear] = x;
    q->size++;
    return 1;
}

int dequeue(struct Queue *q, int *x)
{
    if (isEmpty(q))
        return 0;
    *x = q->item[q->front];
    q->front = (q->front + 1) % N;
    q->size--;
    return 1;
}

int front(struct Queue *q, int *x)
{
    if (isEmpty(q))
        return 0;
    *x = q->item[q->front];
    return 1;
}
#else

void create(struct Queue *q)
{
    q->head = q->tail = NULL;
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

int isEmpty(struct Queue *q) { return q->size == 0; }
int isFull(struct Queue *q)  { return q->size == N; }  /* same limit */
int size(struct Queue *q)    { return q->size; }

int enqueue(struct Queue *q, int x)
{
    struct Node *p;
    if (isFull(q))
        return 0;
    p = malloc(sizeof *p);
    if (p == NULL)
        return 0;
    p->token = x;
    p->next = NULL;
    if (q->tail == NULL)
        q->head = p;
    else
        q->tail->next = p;
    q->tail = p;
    q->rear = (q->rear + 1) % N;
    q->size++;
    return 1;
}

int dequeue(struct Queue *q, int *x)
{
    struct Node *p = q->head;
    if (p == NULL)
        return 0;
    *x = p->token;
    q->head = p->next;
    if (q->head == NULL)
        q->tail = NULL;
    free(p);
    q->front = (q->front + 1) % N;
    q->size--;
    return 1;
}

int front(struct Queue *q, int *x)
{
    if (isEmpty(q))
        return 0;
    *x = q->head->token;
    return 1;
}
#endif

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
