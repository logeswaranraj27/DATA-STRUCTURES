/* Task 2: stack that grows by doubling */
#include <stdlib.h>
#include "stack.h"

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
