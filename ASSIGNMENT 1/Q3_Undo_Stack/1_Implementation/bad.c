/* Task 3: this is MEANT to fail: Stack is opaque */
#include "stack.h"

int main(void)
{
    Stack *s = st_create();
    return s->top;
}
