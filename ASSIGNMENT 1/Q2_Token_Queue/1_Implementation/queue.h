#ifndef QUEUE_H
#define QUEUE_H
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
#endif
