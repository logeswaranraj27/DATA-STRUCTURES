/* Task 2: Seat matrix */
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

void seatMatrix(void)
{
    int r, c, i, j, sum, *s;
    FILE *fp = fopen("seats.txt", "r");
    if (fp == NULL || fscanf(fp, "%d %d", &r, &c) != 2) {
        printf("Cannot read seats.txt\n");
        if (fp != NULL)
            fclose(fp);
        return;
    }
    s = malloc(r * c * sizeof(int));
    if (s == NULL) {
        fclose(fp);
        return;
    }
    for (i = 0; i < r * c; i++)
        if (fscanf(fp, "%d", &s[i]) != 1)
            s[i] = 0;
    fclose(fp);
    for (i = 0; i < r; i++) {
        for (sum = 0, j = 0; j < c; j++)
            sum += s[i * c + j];
        printf("Row %d total = %d\n", i, sum);
    }
    for (j = 0; j < c; j++) {
        for (sum = 0, i = 0; i < r; i++)
            sum += s[i * c + j];
        printf("Column %d total = %d\n", j, sum);
    }
    printf("Transpose:\n");
    for (j = 0; j < c; j++) {
        for (i = 0; i < r; i++)
            printf("%d ", s[i * c + j]);
        printf("\n");
    }
    free(s);
}

int main(void)
{
    seatMatrix();
    return 0;
}
