/* Task 4: Sparse matrix */
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

struct Term {
    int row, col, val;
};

void showTerms(struct Term t[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d %d %d\n", t[i].row, t[i].col, t[i].val);
}

void sparse(void)
{
    static struct Term a[MAX], b[MAX];
    int r, c, n = 0, k = 0, i, j, x;
    FILE *fp = fopen("grid.txt", "r");
    if (fp == NULL || fscanf(fp, "%d %d", &r, &c) != 2) {
        printf("Cannot read grid.txt\n");
        if (fp != NULL)
            fclose(fp);
        return;
    }
    while (n < MAX &&
           fscanf(fp, "%d %d %d", &a[n].row, &a[n].col, &a[n].val) == 3)
        n++;
    fclose(fp);
    printf("Triplet (row col value):\n");
    showTerms(a, n);
    for (j = 0; j < c; j++)            /* transpose, column by column */
        for (i = 0; i < n; i++)
            if (a[i].col == j) {
                b[k].row = j;
                b[k].col = a[i].row;
                b[k].val = a[i].val;
                k++;
            }
    printf("Transpose:\n");
    showTerms(b, k);
    printf("Full matrix (%d x %d):\n", r, c);
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            x = 0;
            for (k = 0; k < n; k++)
                if (a[k].row == i && a[k].col == j)
                    x = a[k].val;
            printf("%d ", x);
        }
        printf("\n");
    }
}

int main(void)
{
    sparse();
    return 0;
}
