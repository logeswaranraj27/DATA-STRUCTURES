/* Task 11: row order vs column order, 5 runs */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define S 4096
static int a[S][S];
int main(void)
{
    int r, i, j;
    volatile long sum = 0;
    for (r = 1; r <= 5; r++) {
        clock_t s = clock();
        double row, col;
        for (i = 0; i < S; i++)
            for (j = 0; j < S; j++)
                sum += a[i][j];
        row = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock();
        for (j = 0; j < S; j++)
            for (i = 0; i < S; i++)
                sum += a[i][j];
        col = (double)(clock() - s) / CLOCKS_PER_SEC;
        printf("run %d: row=%.4f s column=%.4f s\n", r, row, col);
    }
    return 0;
}
