/* Task 10: shifts and hops */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Item {
    int val;
    struct Item *next;
};

int arrayInsert(int a[], int n, int pos, int x)
{
    int i, shifts = 0;
    for (i = n; i > pos; i--) {
        a[i] = a[i - 1];
        shifts++;
    }
    a[pos] = x;
    return shifts;
}

int listInsert(struct Item **head, int pos, int x)
{
    int hops = 0, i;
    struct Item *p, *node = malloc(sizeof *node);
    if (node == NULL)
        return -1;
    node->val = x;
    if (pos == 0 || *head == NULL) {
        node->next = *head;
        *head = node;
        return 0;
    }
    p = *head;
    for (i = 1; i < pos && p->next != NULL; i++) {
        p = p->next;
        hops++;
    }
    node->next = p->next;
    p->next = node;
    return hops;
}

int main(void)
{
    static int a[10001];
    int n, k, i;
    for (n = 1000; n <= 10000; n *= 10) {
        int pos[3];
        pos[0] = 0; pos[1] = n / 2; pos[2] = n;
        for (k = 0; k < 3; k++) {
            struct Item *head = NULL, *p;
            for (i = 0; i < n; i++)
                listInsert(&head, 0, i);
            printf("n=%-6d pos=%-6d shifts=%-6d hops=%d\n", n, pos[k],
                   arrayInsert(a, n, pos[k], 1),
                   listInsert(&head, pos[k], 1));
            while (head != NULL) {
                p = head;
                head = head->next;
                free(p);
            }
        }
    }
    return 0;
}
