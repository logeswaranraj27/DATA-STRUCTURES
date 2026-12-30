/* Task 10: Hanoi moves n = 1..20, time n = 25 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
long moves;
void hanoi(int n, char a, char b, char c, int show)
{
    if (n == 0)
        return;
    hanoi(n - 1, a, c, b, show);
    moves++;
    if (show)
        printf("  %c -> %c\n", a, c);
    hanoi(n - 1, b, a, c, show);
}
int main(void)
{
    int n;
    clock_t s;
    for (n = 1; n <= 20; n++) {
        moves = 0;
        hanoi(n, 'A', 'B', 'C', n <= 4);
        printf("n=%d moves=%ld 2^n-1=%ld\n", n, moves, (1L << n) - 1);
    }
    s = clock();
    hanoi(25, 'A', 'B', 'C', 0);
    printf("n=25 time=%.4f s\n", (double)(clock() - s) / CLOCKS_PER_SEC);
    return 0;
}
