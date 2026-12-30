/* Task 10: sort timing on random input, 5 runs */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long comp;                             /* comparison counter */

int linearSearch(int a[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++) {
        comp++;
        if (a[i] == key)
            return i;
    }
    return -1;
}

int binarySearch(int a[], int n, int key)
{
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = low + (high - low) / 2;
        comp++;
        if (a[mid] == key)
            return mid;
        if (key < a[mid])
            high = mid - 1;
        else
            low = mid + 1;
    }
    return -1;
}

void insertionSort(int a[], int n)
{
    int i, j, x;
    for (i = 1; i < n; i++) {
        x = a[i];
        for (j = i - 1; j >= 0; j--) {
            comp++;
            if (a[j] <= x)
                break;
            a[j + 1] = a[j];
        }
        a[j + 1] = x;
    }
}

void selectionSort(int a[], int n)
{
    int i, j, min, t;
    for (i = 0; i < n - 1; i++) {
        min = i;
        for (j = i + 1; j < n; j++) {
            comp++;
            if (a[j] < a[min])
                min = j;
        }
        t = a[i];
        a[i] = a[min];
        a[min] = t;
    }
}

/* type: 0 = sorted, 1 = reverse, 2 = random */
void fill(int a[], int n, int type)
{
    int i;
    for (i = 0; i < n; i++)
        a[i] = type == 0 ? i : type == 1 ? n - i : rand() % n;
}

static int a[80000];

int main(void)
{
    int n, r;
    printf("n,insertion,selection\n");     /* paste into Excel to plot */
    for (n = 5000; n <= 40000; n *= 2) {
        double x = 0, y = 0;
        for (r = 0; r < 5; r++) {
            clock_t s;
            fill(a, n, 2); s = clock(); insertionSort(a, n);
            x += (double)(clock() - s) / CLOCKS_PER_SEC;
            fill(a, n, 2); s = clock(); selectionSort(a, n);
            y += (double)(clock() - s) / CLOCKS_PER_SEC;
        }
        printf("%d,%.4f,%.4f\n", n, x / 5, y / 5);
    }
    return 0;
}
