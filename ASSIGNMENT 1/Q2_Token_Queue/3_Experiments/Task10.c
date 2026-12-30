/* Task 10: edge cases; build with -DN=1, -DN=2, -DN=5 */
#include <stdio.h>
#include "queue.h"
int main(void)
{
    struct Queue q;
    int i, x;
    create(&q);
    printf("N = %d\n", N);
    printf("Dequeue on empty: %s\n", dequeue(&q, &x) ? "ok" : "failed");
    for (i = 1; i <= N; i++)
        enqueue(&q, i);
    printf("Enqueue on full: %s\n", enqueue(&q, 99) ? "ok" : "failed");
    for (i = 0; i < N; i++) {          /* wrap around */
        dequeue(&q, &x);
        enqueue(&q, 100 + i);
    }
    printf("After wrap: ");
    while (dequeue(&q, &x))
        printf("%d ", x);
    printf("\n");
    return 0;
}
