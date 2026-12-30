#include <stdio.h>
#include <stdlib.h>
#define MAX 100

void show(int a[], int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void insertAt(int a[], int *n, int pos, int x)
{
    int i, shifts = 0;
    if (*n >= MAX || pos < 0 || pos > *n) {
        printf("Insert not possible\n");
        return;
    }
    for (i = *n; i > pos; i--) {
        a[i] = a[i - 1];
        shifts++;
    }
    a[pos] = x;
    (*n)++;
    printf("Insert shifts = %d\n", shifts);
}

void deleteAt(int a[], int *n, int pos)
{
    int i, shifts = 0;
    if (pos < 0 || pos >= *n) {
        printf("Delete not possible\n");
        return;
    }
    for (i = pos; i < *n - 1; i++) {
        a[i] = a[i + 1];
        shifts++;
    }
    (*n)--;
    printf("Delete shifts = %d\n", shifts);
}

int linearSearch(int a[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
        if (a[i] == key)
            return i;
    return -1;
}

void reverse(int a[], int n)
{
    int i, t, swaps = 0;
    for (i = 0; i < n / 2; i++) {
        t = a[i];
        a[i] = a[n - 1 - i];
        a[n - 1 - i] = t;
        swaps++;
    }
    printf("Swaps = %d\n", swaps);
}


void seatMatrix(void)
{
    int r, c, i, j, sum, *s;
    FILE *fp = fopen("seats.txt", "r");
    if (fp == NULL || fscanf(fp, "%d %d", &r, &c) != 2) {
        printf("Cannot read seats.txt\n");
        if (fp != NULL)
            fclose(fp);
        return;
    }
    s = malloc(r * c * sizeof(int));
    if (s == NULL) {
        fclose(fp);
        return;
    }
    for (i = 0; i < r * c; i++)
        if (fscanf(fp, "%d", &s[i]) != 1)
            s[i] = 0;
    fclose(fp);
    for (i = 0; i < r; i++) {
        for (sum = 0, j = 0; j < c; j++)
            sum += s[i * c + j];
        printf("Row %d total = %d\n", i, sum);
    }
    for (j = 0; j < c; j++) {
        for (sum = 0, i = 0; i < r; i++)
            sum += s[i * c + j];
        printf("Column %d total = %d\n", j, sum);
    }
    printf("Transpose:\n");
    for (j = 0; j < c; j++) {
        for (i = 0; i < r; i++)
            printf("%d ", s[i * c + j]);
        printf("\n");
    }
    free(s);
}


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

void task1(void)
{
    int a[MAX], n = 0, x;
    FILE *fp = fopen("waiting.txt", "r");
    if (fp == NULL) {
        printf("Cannot open waiting.txt\n");
    } else {
        while (n < MAX && fscanf(fp, "%d", &x) == 1)
            a[n++] = x;
        fclose(fp);
        show(a, n);
        insertAt(a, &n, 2, 99);
        show(a, n);
        deleteAt(a, &n, 0);
        show(a, n);
        printf("99 found at index %d\n", linearSearch(a, n, 99));
        reverse(a, n);
        show(a, n);
    }
}

void task2(void)
{
    seatMatrix();
}

void task3(void)
{
    int A[6][8];
    long formula = loc_row(0, 2, 5, 0, 0, 7, sizeof(int));
    long actual = (char *)&A[2][5] - (char *)&A[0][0];
    printf("Formula offset = %ld, Actual offset = %ld\n", formula, actual);
    printf("Row major Loc(A[2][7]) = %ld\n",
           loc_row(1000, 2, 7, -5, 3, 20, 4));
    printf("Column major Loc(A[2][7]) = %ld\n",
           loc_col(1000, 2, 7, -5, 10, 3, 4));
}

void task4(void)
{
    sparse();
}

int main(void)
{
    printf("\n--- Task 1 ---\n");
    task1();
    printf("\n--- Task 2 ---\n");
    task2();
    printf("\n--- Task 3 ---\n");
    task3();
    printf("\n--- Task 4 ---\n");
    task4();
    return 0;
}
