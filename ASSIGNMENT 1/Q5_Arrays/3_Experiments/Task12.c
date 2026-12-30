/* Task 12: full vs triplet at different densities */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
struct Term { int row, col, val; };
static int m[100][100], t[100][100];
static struct Term a[4000], b[4000];
int main(void)
{
    int d[] = {1, 5, 10, 30, 40}, k, i, j, n, r, x;
    for (k = 0; k < 5; k++) {
        double full, trip;
        clock_t s;
        n = 0;
        for (i = 0; i < 100; i++)
            for (j = 0; j < 100; j++) {
                m[i][j] = (i * 100 + j) % 100 < d[k];
                if (m[i][j]) {
                    a[n].row = i; a[n].col = j; a[n].val = 1;
                    n++;
                }
            }
        s = clock();
        for (r = 0; r < 100; r++)
            for (i = 0; i < 100; i++)
                for (j = 0; j < 100; j++)
                    t[j][i] = m[i][j];
        full = (double)(clock() - s) / CLOCKS_PER_SEC / 100;
        s = clock();
        for (r = 0; r < 100; r++) {
            x = 0;
            for (j = 0; j < 100; j++)
                for (i = 0; i < n; i++)
                    if (a[i].col == j) {
                        b[x].row = j; b[x].col = a[i].row;
                        b[x].val = a[i].val;
                        x++;
                    }
        }
        trip = (double)(clock() - s) / CLOCKS_PER_SEC / 100;
        printf("%2d%%: full=%zu B %.6f s | triplet=%zu B %.6f s\n", d[k],
               sizeof m, full, n * sizeof(struct Term), trip);
    }
    return 0;
}
