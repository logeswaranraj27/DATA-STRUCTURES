/* Task 2: circular array queue */
#include "queue.h"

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
