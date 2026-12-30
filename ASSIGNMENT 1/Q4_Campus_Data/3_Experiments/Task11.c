/* Task 11: traversal time, 10 runs */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
struct Node { int val; struct Node *next; };
int main(void)
{
    int n, i, r;
    for (n = 100000; n <= 1000000; n *= 10) {
        int *a = malloc(n * sizeof(int));
        struct Node *head = NULL, *p;
        volatile long sum = 0;
        double ta = 0, tl = 0;
        clock_t s;
        if (a == NULL)
            return 1;
        for (i = 0; i < n; i++) {
            a[i] = 1;
            p = malloc(sizeof *p);
            if (p == NULL)
                return 1;
            p->val = 1;
            p->next = head;
            head = p;
        }
        for (r = 0; r < 10; r++) {
            s = clock();
            for (i = 0; i < n; i++)
                sum += a[i];
            ta += (double)(clock() - s) / CLOCKS_PER_SEC;
            s = clock();
            for (p = head; p != NULL; p = p->next)
                sum += p->val;
            tl += (double)(clock() - s) / CLOCKS_PER_SEC;
        }
        printf("n=%d array=%.6f s list=%.6f s\n", n, ta / 10, tl / 10);
        while (head != NULL) {
            p = head;
            head = head->next;
            free(p);
        }
        free(a);
    }
    return 0;
}
