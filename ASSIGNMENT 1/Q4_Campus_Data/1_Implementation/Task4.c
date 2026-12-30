/* Task 4: Insertion shifts and hops */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#define NB 8
#define MAX 100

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
    int a[MAX], n = 10, i, pos[3] = {0, 5, 10};
    const char *where[3] = {"Front", "Middle", "End"};
    struct Item *head, *p;
    int k;
    for (k = 0; k < 3; k++) {
        head = NULL;
        for (i = n - 1; i >= 0; i--) {
            a[i] = i;
            listInsert(&head, 0, i);
        }
        printf("%-6s shifts = %d, hops = %d\n", where[k],
               arrayInsert(a, n, pos[k], 99),
               listInsert(&head, pos[k], 99));
        while (head != NULL) {
            p = head;
            head = head->next;
            free(p);
        }
    }
    return 0;
}
