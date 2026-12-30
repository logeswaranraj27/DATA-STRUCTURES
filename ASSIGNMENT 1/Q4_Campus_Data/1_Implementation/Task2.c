/* Task 2: Array, list, stack, queue */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#define NB 8
#define MAX 100

char names[NB][20];

struct Node {
    char name[20];
    struct Node *next;
};

int loadNames(FILE *fp)
{
    int i, n;
    if (fp == NULL || fscanf(fp, "%d", &n) != 1 || n != NB) {
        printf("Cannot read campus.txt\n");
        return 0;
    }
    for (i = 0; i < NB; i++)
        if (fscanf(fp, "%19s", names[i]) != 1)
            names[i][0] = '\0';
    return 1;
}

void structures(void)
{
    struct Node *head = NULL, *tail = NULL, *p;
    int i, top, front, ok;
    FILE *fp = fopen("campus.txt", "r");
    ok = loadNames(fp);
    if (fp != NULL)
        fclose(fp);
    if (!ok)
        return;
    printf("Array: ");
    for (i = 0; i < NB; i++)
        printf("%s ", names[i]);
    for (i = 0; i < NB; i++) {         /* build linked list */
        p = malloc(sizeof *p);
        if (p == NULL)
            return;
        strcpy(p->name, names[i]);
        p->next = NULL;
        if (head == NULL)
            head = p;
        else
            tail->next = p;
        tail = p;
    }
    printf("\nList:  ");
    for (p = head; p != NULL; p = p->next)
        printf("%s ", p->name);
    printf("\nStack: ");              /* last in, first out */
    for (top = NB - 1; top >= 0; top--)
        printf("%s ", names[top]);
    printf("\nQueue: ");              /* first in, first out */
    for (front = 0; front < NB; front++)
        printf("%s ", names[front]);
    printf("\n");
    while (head != NULL) {
        p = head;
        head = head->next;
        free(p);
    }
}

int main(void)
{
    structures();
    return 0;
}
