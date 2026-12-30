/* Task 1: Basic recursion */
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

int main(void)
{
    int a[] = {2, 5, 8, 12, 16, 23, 38};
    printf("fact(5) = %llu\n", fact(5));
    printf("gcd(48,18) = %d\n", gcd(48, 18));
    printf("power(2,10) = %.0f\n", power(2, 10));
    printf("23 at index %d\n", bsearchRec(a, 0, 6, 23));
    return 0;
}
