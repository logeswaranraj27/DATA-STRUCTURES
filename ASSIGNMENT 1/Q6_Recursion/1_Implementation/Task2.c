/* Task 2: Fibonacci three ways */
#include <stdio.h>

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
    int n = 20;
    printf("Plain = %lld", fib(n));
    printf(", calls = %ld\n", calls);
    printf("Memo  = %lld", fibMemo(n));
    printf(", calls = %ld\n", memoCalls);
    printf("Loop  = %lld", fibLoop(n));
    printf(", steps = %ld\n", loops);
    return 0;
}
