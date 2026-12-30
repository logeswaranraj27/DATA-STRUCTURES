/* Task 3: Tower of Hanoi */
#include <stdio.h>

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

int main(void)
{
    hanoi(3, 'A', 'B', 'C');
    printf("Total moves = %d\n", moves);
    return 0;
}
