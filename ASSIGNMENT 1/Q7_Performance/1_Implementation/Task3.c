/* Task 3: Timing harness */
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


int work[N];

void sortRandom(void)
{
    fill(work, N, 2);
    insertionSort(work, N);
}

void sortSorted(void)
{
    fill(work, N, 0);
    insertionSort(work, N);
}

void sortReverse(void)
{
    fill(work, N, 1);
    insertionSort(work, N);
}

/* repeats op until 0.1 s has passed (time includes filling the array) */
void timeIt(const char *name, void (*op)(void))
{
    long reps = 0;
    double sec;
    clock_t start = clock();
    do {
        op();
        reps++;
        sec = (double)(clock() - start) / CLOCKS_PER_SEC;
    } while (sec < 0.1);
    printf("%s: %.9f s per run\n", name, sec / reps);
}

int main(void)
{
    timeIt("Sorted ", sortSorted);
    timeIt("Reverse", sortReverse);
    timeIt("Random ", sortRandom);
    return 0;
}
