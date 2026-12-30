/* Task 12: edge cases */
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
    int a[] = {1, 3, 5};
    printf("fact(0)=%llu fact(1)=%llu\n", fact(0), fact(1));
    printf("fact(20)=%llu\n", fact(20));
    printf("fact(21)=%llu (overflow, wrong)\n", fact(21));
    printf("gcd(0,0)=%d gcd(0,5)=%d\n", gcd(0, 0), gcd(0, 5));
    printf("power(2,0)=%.0f power(2,-2)=%.2f\n", power(2, 0), power(2, -2));
    printf("absent key: %d\n", bsearchRec(a, 0, 2, 4));
    printf("empty array: %d\n", bsearchRec(a, 0, -1, 4));
    return 0;
}
