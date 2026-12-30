/* Task 3: linked list queue */
#include <stdlib.h>
#ifndef USE_LIST
#define USE_LIST
#endif
#include "queue.h"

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
