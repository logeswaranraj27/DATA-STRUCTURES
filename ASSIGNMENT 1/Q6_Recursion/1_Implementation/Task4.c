/* Task 4: Tail recursion and loop */
#include <stdio.h>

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

int main(void)
{
    printf("Tail = %llu\n", factTail(10, 1));
    printf("Loop = %llu\n", factLoop(10));
    return 0;
}
