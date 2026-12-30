/* Task 9: comparisons: best, average, worst */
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
    int n, type, i;
    const char *name[] = {"sorted ", "reverse", "random "};
    for (n = 10; n <= 10000; n *= 10) {
        long best, avg = 0, worst;
        fill(a, n, 0);
        comp = 0; linearSearch(a, n, 0); best = comp;
        comp = 0; linearSearch(a, n, -1); worst = comp;
        for (i = 0; i < n; i++) { comp = 0; linearSearch(a, n, i); avg += comp; }
        printf("n=%d linear best=%ld avg=%ld worst=%ld\n",
               n, best, avg / n, worst);
        comp = 0; binarySearch(a, n, a[(n - 1) / 2]); best = comp;
        comp = 0; binarySearch(a, n, n); worst = comp;
        for (avg = 0, i = 0; i < n; i++) {
            comp = 0; binarySearch(a, n, i); avg += comp;
        }
        printf("n=%d binary best=%ld avg=%ld worst=%ld\n",
               n, best, avg / n, worst);
        for (type = 0; type < 3; type++) {
            fill(a, n, type); comp = 0; insertionSort(a, n);
            printf("  insertion %s = %ld", name[type], comp);
            fill(a, n, type); comp = 0; selectionSort(a, n);
            printf("   selection = %ld\n", comp);
        }
    }
    return 0;
}
