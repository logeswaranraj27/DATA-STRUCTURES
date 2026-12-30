/* Task 12: 20000 look-ups in 50000 records */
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

int cmp(const void *x, const void *y)
{
    return *(const int *)x - *(const int *)y;
}
int main(void)
{
    static int key[20000];
    int n = 50000, q = 20000, i, way;
    volatile int found;
    const char *name[] = {"linear each time", "insertion sort + binary",
                          "qsort + binary"};
    for (i = 0; i < q; i++)
        key[i] = rand() % n;
    for (way = 0; way < 3; way++) {
        clock_t s;
        srand(5);
        fill(a, n, 2);
        s = clock();
        if (way == 1)
            insertionSort(a, n);
        if (way == 2)
            qsort(a, n, sizeof(int), cmp);
        for (i = 0; i < q; i++)
            found = way == 0 ? linearSearch(a, n, key[i])
                             : binarySearch(a, n, key[i]);
        printf("%s: %.4f s\n", name[way],
               (double)(clock() - s) / CLOCKS_PER_SEC);
    }
    (void)found;
    return 0;
}
