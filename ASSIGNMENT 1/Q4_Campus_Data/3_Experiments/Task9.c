/* Task 9: overflow and float comparison */
#include <stdio.h>
#include <limits.h>
int main(void)
{
    unsigned char c = 255;
    unsigned int u = UINT_MAX;
    double a = 0.1, b = 0.2;
    float x = 0.1f, y = 0.2f;
    c++;
    u++;
    printf("255 + 1 = %d\nUINT_MAX + 1 = %u\n", c, u);
    printf("double: %d  (%.17f)\n", a + b == 0.3, a + b);
    printf("float : %d  (%.9f)\n", (float)(x + y) == 0.3f, x + y);
    return 0;
}
