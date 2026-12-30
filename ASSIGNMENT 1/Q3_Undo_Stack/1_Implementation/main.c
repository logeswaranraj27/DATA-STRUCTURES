/* Task 3: replay edits.txt using only stack.h */
#include <stdio.h>
#include "stack.h"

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
