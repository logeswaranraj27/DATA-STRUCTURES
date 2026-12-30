/* Task 1: 1-D array operations */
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

int main(void)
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
    return 0;
}
