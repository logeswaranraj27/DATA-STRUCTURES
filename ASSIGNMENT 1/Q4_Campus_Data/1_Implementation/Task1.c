/* Task 1: Data types */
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

int main(void)
{
    types();
    return 0;
}
