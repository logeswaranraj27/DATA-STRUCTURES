/* Task 9: computed vs actual offset, 6 x 8, lower bounds 1 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* lb = lower bound, ub = upper bound, w = element size */
long loc_row(long base, int i, int j, int lb1, int lb2, int ub2, int w)
{
    int cols = ub2 - lb2 + 1;
    return base + w * ((long)(i - lb1) * cols + (j - lb2));
}

long loc_col(long base, int i, int j, int lb1, int ub1, int lb2, int w)
{
    int rows = ub1 - lb1 + 1;
    return base + w * ((long)(j - lb2) * rows + (i - lb1));
}

int main(void)
{
    static int A[6][8];
    int k;
    srand(1);
    printf("i j computed actual\n");
    for (k = 0; k < 10; k++) {
        int i = 1 + rand() % 6, j = 1 + rand() % 8;
        printf("%d %d %ld %ld\n", i, j,
               loc_row(0, i, j, 1, 1, 8, sizeof(int)),
               (long)((char *)&A[i - 1][j - 1] - (char *)A));
    }
    return 0;
}
