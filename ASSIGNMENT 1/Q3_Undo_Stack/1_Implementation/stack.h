#ifndef STACK_H
#define STACK_H

typedef struct Stack Stack;            /* opaque: fields are hidden */
typedef enum { ST_OK, ST_EMPTY, ST_NOMEM } Status;

Stack *st_create(void);
void st_destroy(Stack *s);
Status st_push(Stack *s, int x);
Status st_pop(Stack *s, int *x);
Status st_peek(const Stack *s, int *x);
int st_size(const Stack *s);
int st_is_empty(const Stack *s);
#endif
