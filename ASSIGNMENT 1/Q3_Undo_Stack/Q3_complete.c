/* Q3 complete: whole stack program in one file */
#include <stdio.h>
#include <stdlib.h>


typedef struct Stack Stack;            /* opaque: fields are hidden */
typedef enum { ST_OK, ST_EMPTY, ST_NOMEM } Status;

Stack *st_create(void);
void st_destroy(Stack *s);
Status st_push(Stack *s, int x);
Status st_pop(Stack *s, int *x);
Status st_peek(const Stack *s, int *x);
int st_size(const Stack *s);
int st_is_empty(const Stack *s);

struct Stack {
    int *data;
    int top;
    int capacity;
};

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (s == NULL)
        return NULL;
    s->capacity = 4;
    s->top = -1;
    s->data = malloc(s->capacity * sizeof(int));
    if (s->data == NULL) {
        free(s);
        return NULL;
    }
    return s;
}

void st_destroy(Stack *s)
{
    if (s != NULL) {
        free(s->data);
        free(s);
    }
}

Status st_push(Stack *s, int x)
{
    int *bigger;
    if (s->top + 1 == s->capacity) {   /* full: double the size */
        bigger = realloc(s->data, 2 * s->capacity * sizeof(int));
        if (bigger == NULL)
            return ST_NOMEM;
        s->data = bigger;
        s->capacity *= 2;
    }
    s->data[++s->top] = x;
    return ST_OK;
}

Status st_pop(Stack *s, int *x)
{
    if (s->top == -1)
        return ST_EMPTY;
    *x = s->data[s->top--];
    return ST_OK;
}

Status st_peek(const Stack *s, int *x)
{
    if (s->top == -1)
        return ST_EMPTY;
    *x = s->data[s->top];
    return ST_OK;
}

int st_size(const Stack *s) { return s->top + 1; }
int st_is_empty(const Stack *s) { return s->top == -1; }

int main(void)
{
    char line[50];
    int x, n, pushes = 0, pops = 0, actions = 0;
    Stack *s = st_create();
    FILE *fp = fopen("edits.txt", "r");
    if (s == NULL || fp == NULL) {
        printf("Cannot start (check edits.txt)\n");
        st_destroy(s);
        if (fp != NULL)
            fclose(fp);
        return 1;
    }
    while (fgets(line, sizeof line, fp) != NULL) {
        if (sscanf(line, "U %d", &n) == 1) {
            while (n > 0 && st_pop(s, &x) == ST_OK) {
                pops++;
                n--;
            }
        } else if (sscanf(line, "%d", &x) == 1) {
            if (st_push(s, x) == ST_OK)
                pushes++;
        } else {
            continue;
        }
        actions++;
        if (actions % 1000 == 0) {
            if (st_peek(s, &x) == ST_OK)
                printf("After %d: size=%d top=%d\n", actions, st_size(s), x);
            else
                printf("After %d: size=0 (empty)\n", actions);
        }
    }
    printf("Pushes=%d Pops=%d Final size=%d\n", pushes, pops, st_size(s));
    fclose(fp);
#ifndef LEAK
    st_destroy(s);
#endif
    return 0;
}
