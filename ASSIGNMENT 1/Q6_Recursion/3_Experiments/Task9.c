/* Task 9: Fibonacci calls and time */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long calls, memoCalls, loops;
long long memo[91];

long long fib(int n)
{
    calls++;
    if (n < 2)
        return n;
    return fib(n - 1) + fib(n - 2);
}

long long fibMemo(int n)
{
    memoCalls++;
    if (n < 2)
        return n;
    if (memo[n] == 0)
        memo[n] = fibMemo(n - 1) + fibMemo(n - 2);
    return memo[n];
}

long long fibLoop(int n)
{
    long long a = 0, b = 1, t;
    int i;
    for (i = 0; i < n; i++) {
        t = a + b;
        a = b;
        b = t;
        loops++;
    }
    return a;
}

int main(void)
{
    int ns[] = {10, 20, 30, 35}, k, i;
    for (k = 0; k < 4; k++) {
        int n = ns[k];
        double a, b, c;
        clock_t s;
        calls = memoCalls = loops = 0;
        for (i = 0; i <= n; i++)
            memo[i] = 0;
        s = clock(); fib(n);
        a = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock(); fibMemo(n);
        b = (double)(clock() - s) / CLOCKS_PER_SEC;
        s = clock(); fibLoop(n);
        c = (double)(clock() - s) / CLOCKS_PER_SEC;
        printf("n=%d plain %ld calls %.6f s | memo %ld calls %.6f s | "
               "loop %ld steps %.6f s\n", n, calls, a, memoCalls, b, loops, c);
    }
    return 0;
}
