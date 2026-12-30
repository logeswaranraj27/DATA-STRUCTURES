/* Task 12: matrix vs list memory, V=100 E=300 */
#include <stdio.h>
struct Edge { int to; struct Edge *next; };
int main(void)
{
    int V = 100, E = 300;
    static int m[100][100];
    printf("Matrix: %zu bytes\n", sizeof m);
    /* undirected: every edge is stored twice */
    printf("List  : %zu bytes\n",
           V * sizeof(struct Edge *) + 2 * E * sizeof(struct Edge));
    return 0;
}
