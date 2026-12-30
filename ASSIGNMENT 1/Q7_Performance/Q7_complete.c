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


void fragments(int n)
{
    long a = 0, b = 0, c = 0, d = 0;
    int i, j;
    for (i = 0; i < n; i++)            /* (a) */
        a++;
    for (i = 0; i < n; i++)            /* (b) */
        for (j = 0; j < n; j++)
            b++;
    for (i = 1; i < n; i *= 2)         /* (c) */
        c++;
    for (i = 0; i < n; i++)            /* (d) */
        for (j = 0; j < i; j++)
            d++;
    printf("n=%d a=%ld b=%ld c=%ld d=%ld\n", n, a, b, c, d);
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


int depth = 0, maxDepth = 0;

int binaryRec(int a[], int low, int high, int key)
{
    int mid, r;
    if (low > high)
        return -1;
    if (++depth > maxDepth)
        maxDepth = depth;
    mid = low + (high - low) / 2;
    if (a[mid] == key)
        r = mid;
    else if (key < a[mid])
        r = binaryRec(a, low, mid - 1, key);
    else
        r = binaryRec(a, mid + 1, high, key);
    depth--;
    return r;
}

void task1(void)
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
}

void task2(void)
{
    fragments(10);
    fragments(100);
    fragments(1000);
}

void task3(void)
{
    timeIt("Sorted ", sortSorted);
    timeIt("Reverse", sortReverse);
    timeIt("Random ", sortRandom);
}

void task4(void)
{
    int a[N], i;
    for (i = 0; i < N; i++)
        a[i] = i;
    binaryRec(a, 0, N - 1, N);
    printf("Auxiliary bytes (approx. local variables):\n");
    printf("Linear search  = %zu\n", sizeof(int));
    printf("Binary search  = %zu\n", 3 * sizeof(int));
    printf("Insertion sort = %zu\n", 3 * sizeof(int));
    printf("Selection sort = %zu\n", 4 * sizeof(int));
    printf("Max recursion depth = %d\n", maxDepth);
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
