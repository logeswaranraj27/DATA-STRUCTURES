#include <stdio.h>

unsigned long long fact(int n)
{
    if (n <= 1)
        return 1;
    return n * fact(n - 1);
}

int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

double power(double x, int n)          /* repeated squaring */
{
    double half;
    if (n < 0)
        return 1 / power(x, -n);
    if (n == 0)
        return 1;
    half = power(x, n / 2);
    if (n % 2 == 0)
        return half * half;
    return x * half * half;
}

int bsearchRec(int a[], int low, int high, int key)
{
    int mid;
    if (low > high)
        return -1;
    mid = low + (high - low) / 2;
    if (a[mid] == key)
        return mid;
    if (key < a[mid])
        return bsearchRec(a, low, mid - 1, key);
    return bsearchRec(a, mid + 1, high, key);
}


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


int moves = 0;

void hanoi(int n, char from, char aux, char to)
{
    if (n == 0)
        return;
    hanoi(n - 1, from, to, aux);
    printf("Move disk %d: %c -> %c\n", n, from, to);
    moves++;
    hanoi(n - 1, aux, from, to);
}


unsigned long long factTail(int n, unsigned long long acc)
{
    if (n <= 1)
        return acc;
    return factTail(n - 1, acc * n);
}

unsigned long long factLoop(int n)
{
    unsigned long long acc = 1;
    while (n > 1) {
        acc *= n;
        n--;
    }
    return acc;
}

void task1(void)
{
    int a[] = {2, 5, 8, 12, 16, 23, 38};
    printf("fact(5) = %llu\n", fact(5));
    printf("gcd(48,18) = %d\n", gcd(48, 18));
    printf("power(2,10) = %.0f\n", power(2, 10));
    printf("23 at index %d\n", bsearchRec(a, 0, 6, 23));
}

void task2(void)
{
    int n = 20;
    printf("Plain = %lld", fib(n));
    printf(", calls = %ld\n", calls);
    printf("Memo  = %lld", fibMemo(n));
    printf(", calls = %ld\n", memoCalls);
    printf("Loop  = %lld", fibLoop(n));
    printf(", steps = %ld\n", loops);
}

void task3(void)
{
    hanoi(3, 'A', 'B', 'C');
    printf("Total moves = %d\n", moves);
}

void task4(void)
{
    printf("Tail = %llu\n", factTail(10, 1));
    printf("Loop = %llu\n", factLoop(10));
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
