/* Task 12: bytes for 1000 tokens */
#include <stdio.h>
#include "queue.h"
int main(void)
{
#ifdef USE_LIST
    printf("List: header %zu + 1000 x node %zu = %zu bytes\n",
           sizeof(struct Queue), sizeof(struct Node),
           sizeof(struct Queue) + 1000 * sizeof(struct Node));
#else
    /* build with -DN=1000 */
    printf("Array: N=%d, total = %zu bytes\n", N, sizeof(struct Queue));
#endif
    return 0;
}
