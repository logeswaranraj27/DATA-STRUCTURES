/* Task 12: linked list stack, same stack.h */
#include <stdlib.h>
#include "stack.h"
struct Node { int val; struct Node *next; };
struct Stack { struct Node *top; int size; };

Stack *st_create(void)
{
    Stack *s = malloc(sizeof *s);
    if (s != NULL) {
        s->top = NULL;
        s->size = 0;
    }
    return s;
}
Status st_push(Stack *s, int x)
{
    struct Node *p = malloc(sizeof *p);
    if (p == NULL)
        return ST_NOMEM;
    p->val = x;
    p->next = s->top;
    s->top = p;
    s->size++;
    return ST_OK;
}
Status st_pop(Stack *s, int *x)
{
    struct Node *p = s->top;
    if (p == NULL)
        return ST_EMPTY;
    *x = p->val;
    s->top = p->next;
    free(p);
    s->size--;
    return ST_OK;
}
Status st_peek(const Stack *s, int *x)
{
    if (s->top == NULL)
        return ST_EMPTY;
    *x = s->top->val;
    return ST_OK;
}
int st_size(const Stack *s) { return s->size; }
int st_is_empty(const Stack *s) { return s->size == 0; }
void st_destroy(Stack *s)
{
    int x;
    if (s == NULL)
        return;
    while (st_pop(s, &x) == ST_OK)
        ;
    free(s);
}
