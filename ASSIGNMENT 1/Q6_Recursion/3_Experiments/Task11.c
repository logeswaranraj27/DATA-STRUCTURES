/* Task 11: stack depth limit; usage: ./t n tail(0/1) */
#include <stdio.h>
#include <stdlib.h>
long long sum(int n)
{
    if (n == 0)
        return 0;
    return n + sum(n - 1);
}
long long sumTail(int n, long long acc)
{
    if (n == 0)
        return acc;
    return sumTail(n - 1, acc + n);
}
int main(int argc, char *argv[])
{
    int n;
    if (argc < 3)
        return 1;
    n = atoi(argv[1]);
    printf("sum = %lld\n", atoi(argv[2]) ? sumTail(n, 0) : sum(n));
    return 0;
}
