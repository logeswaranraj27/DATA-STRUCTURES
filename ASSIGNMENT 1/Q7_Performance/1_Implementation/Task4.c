/* Task 4: Space and depth */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 1000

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

int main(void)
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
    return 0;
}
