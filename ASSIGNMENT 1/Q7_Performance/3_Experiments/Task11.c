/* Task 11: doubling ratio T(2n)/T(n) */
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

double timeIt(int what, int n)
{
    long r, reps = what == 0 ? 2000 : what == 1 ? 1000000 : 1;
    int i;
    volatile int found;
    clock_t s;
    if (what == 2)
        fill(a, n, 1);                 /* worst case for insertion */
    else
        fill(a, n, 0);
    s = clock();
    for (r = 0; r < reps; r++) {
        if (what == 0)
            found = linearSearch(a, n, -1);
        else if (what == 1)
            found = binarySearch(a, n, -1);
        else
            insertionSort(a, n);
    }
    for (i = 0; i < 1; i++)
        found = a[i];
    (void)found;
    return (double)(clock() - s) / CLOCKS_PER_SEC / reps;
}
int main(void)
{
    const char *name[] = {"linear", "binary", "insertion"};
    int w, n;
    for (w = 0; w < 3; w++)
        for (n = 10000; n <= 20000; n *= 2)
            printf("%s n=%d ratio=%.2f\n", name[w], n,
                   timeIt(w, 2 * n) / timeIt(w, n));
    return 0;
}
