/* Task 11: doubling vs +10 growth, 100000 pushes */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void test(int dbl)
{
    int cap = 4, n, *a = malloc(cap * sizeof(int)), *b;
    long calls = 0, copied = 0;
    clock_t s = clock();
    if (a == NULL)
        return;
    for (n = 0; n < 100000; n++) {
        if (n == cap) {
            cap = dbl ? cap * 2 : cap + 10;
            b = realloc(a, cap * sizeof(int));
            if (b == NULL)
                break;
            a = b;
            calls++;
            copied += n;      /* worst case: all items move */
        }
        a[n] = n;
    }
    printf("%s: reallocs=%ld copied=%ld time=%.6f s\n",
           dbl ? "Double" : "+10   ", calls, copied,
           (double)(clock() - s) / CLOCKS_PER_SEC);
    free(a);
}
int main(void)
{
    test(1);
    test(0);
    return 0;
}
