/* Task 11: time enqueue-dequeue pairs, 5 runs */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "queue.h"
int main(void)
{
    struct Queue q;
    int n, r, i, x;
    create(&q);
    for (n = 100000; n <= 1000000; n *= 10) {
        double sum = 0;
        for (r = 0; r < 5; r++) {
            clock_t s = clock();
            for (i = 0; i < n; i++) {
                enqueue(&q, i);
                dequeue(&q, &x);
            }
            sum += (double)(clock() - s) / CLOCKS_PER_SEC;
        }
        printf("%d pairs: mean %.6f s\n", n, sum / 5);
    }
    return 0;
}
