#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <float.h>
#define NB 8
#define MAX 100

void types(void)
{
    unsigned char c = UCHAR_MAX;
    unsigned int u = UINT_MAX;
    printf("char   %zu  %d to %d\n", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("short  %zu  %d to %d\n", sizeof(short), SHRT_MIN, SHRT_MAX);
    printf("int    %zu  %d to %d\n", sizeof(int), INT_MIN, INT_MAX);
    printf("long   %zu  %ld to %ld\n", sizeof(long), LONG_MIN, LONG_MAX);
    printf("float  %zu  %e to %e\n", sizeof(float), FLT_MIN, FLT_MAX);
    printf("double %zu  %e to %e\n", sizeof(double), DBL_MIN, DBL_MAX);
    c++;
    u++;
    printf("UCHAR_MAX + 1 = %d\n", c);
    printf("UINT_MAX + 1 = %u\n", u);
}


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

void task1(void)
{
    types();
}

void task2(void)
{
    structures();
}

void task3(void)
{
    campusMap();
}

void task4(void)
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
}

int main(void)
{
    printf("\n--- Task 1 ---\n");
    task1();
    printf("\n--- Task 2 ---\n");
    task2();
    printf("\n--- Task 3 ---\n");
    task3();
    printf("\n--- Task 4 ---\n");
    task4();
    return 0;
}
