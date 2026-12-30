/* Task 1: Searches and sorts */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 1000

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

int main(void)
{
    int a[N], type;
    const char *name[] = {"Sorted", "Reverse", "Random"};
    for (type = 0; type < 3; type++) {
        printf("%s input, n = %d\n", name[type], N);
        fill(a, N, type);
        comp = 0;
        linearSearch(a, N, a[N - 1]);
        printf("  Linear    = %ld\n", comp);
        comp = 0;
        insertionSort(a, N);
        printf("  Insertion = %ld\n", comp);
        comp = 0;
        binarySearch(a, N, a[N - 1]);
        printf("  Binary    = %ld\n", comp);
        fill(a, N, type);
        comp = 0;
        selectionSort(a, N);
        printf("  Selection = %ld\n", comp);
    }
    return 0;
}
