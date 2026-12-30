/* Task 10: insert shifts */
#include <stdio.h>
int main(void)
{
    int n, k;
    printf("n      index  shifts(n - index)\n");
    for (n = 1000; n <= 10000; n *= 10) {
        static int a[10001];
        int pos[3];
        pos[0] = 0; pos[1] = n / 2; pos[2] = n;
        for (k = 0; k < 3; k++) {
            int i, shifts = 0;
            for (i = n; i > pos[k]; i--) {
                a[i] = a[i - 1];
                shifts++;
            }
            printf("%-6d %-6d %d\n", n, pos[k], shifts);
        }
    }
    return 0;
}
