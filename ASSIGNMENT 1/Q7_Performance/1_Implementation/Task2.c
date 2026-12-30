/* Task 2: Frequency counters */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 1000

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

int main(void)
{
    fragments(10);
    fragments(100);
    fragments(1000);
    return 0;
}
