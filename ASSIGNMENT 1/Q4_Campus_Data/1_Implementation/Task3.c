/* Task 3: Matrix and tree */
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


void campusMap(void)
{
    int adj[NB][NB] = {0};
    char dept[MAX][20], up[20];
    int parent[MAX], e, d, i, j, u, v;
    FILE *fp = fopen("campus.txt", "r");
    if (!loadNames(fp)) {
        if (fp != NULL)
            fclose(fp);
        return;
    }
    if (fscanf(fp, "%d", &e) != 1)
        e = 0;
    for (i = 0; i < e; i++)
        if (fscanf(fp, "%d %d", &u, &v) == 2 &&
            u >= 0 && u < NB && v >= 0 && v < NB)
            adj[u][v] = adj[v][u] = 1;
    if (fscanf(fp, "%d", &d) != 1 || d > MAX)
        d = 0;
    for (i = 0; i < d; i++) {
        if (fscanf(fp, "%19s %19s", dept[i], up) != 2)
            break;
        parent[i] = -1;
        for (j = 0; j < i; j++)        /* parent is listed earlier */
            if (strcmp(dept[j], up) == 0)
                parent[i] = j;
    }
    d = i;
    fclose(fp);
    printf("Neighbours of %s: ", names[0]);
    for (j = 0; j < NB; j++)
        if (adj[0][j])
            printf("%s ", names[j]);
    printf("\nChildren of %s: ", d > 0 ? dept[0] : "-");
    for (i = 0; i < d; i++)
        if (parent[i] == 0)
            printf("%s ", dept[i]);
    printf("\n");
}

int main(void)
{
    campusMap();
    return 0;
}
