/* Task 3: Address calculation */
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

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
    int A[6][8];
    long formula = loc_row(0, 2, 5, 0, 0, 7, sizeof(int));
    long actual = (char *)&A[2][5] - (char *)&A[0][0];
    printf("Formula offset = %ld, Actual offset = %ld\n", formula, actual);
    printf("Row major Loc(A[2][7]) = %ld\n",
           loc_row(1000, 2, 7, -5, 3, 20, 4));
    printf("Column major Loc(A[2][7]) = %ld\n",
           loc_col(1000, 2, 7, -5, 10, 3, 4));
    return 0;
}
