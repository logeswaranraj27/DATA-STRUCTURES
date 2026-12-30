/* Task 3: Parallel arrays */
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define MAX 100

struct MealRecord {
    int id;
    char name[30];
    char meal;
    int qty;
    float rate;
};
struct MealRecord rec[MAX];
int count = 0;

/* reads the file; bad lines are reported with line number */
void readFile(void)
{
    char line[200];
    int no = 0;
    struct MealRecord r;
    FILE *fp = fopen("mess.txt", "r");
    count = 0;
    if (fp == NULL) {
        printf("Cannot open mess.txt\n");
        return;
    }
    while (count < MAX && fgets(line, sizeof line, fp) != NULL) {
        no++;
        if (sscanf(line, "%d %29s %c %d %f",
                   &r.id, r.name, &r.meal, &r.qty, &r.rate) != 5
            || (r.meal != 'B' && r.meal != 'L' && r.meal != 'D')
            || r.qty < 0 || r.rate < 0)
            printf("Malformed line %d\n", no);
        else
            rec[count++] = r;
    }
    fclose(fp);
    printf("Records read: %d\n", count);
}


int ids[MAX], qty[MAX];
float rate[MAX];

void parallelBills(void)
{
    int i, j;
    float total;
    for (i = 0; i < count; i++) {      /* copy into parallel arrays */
        ids[i] = rec[i].id;
        qty[i] = rec[i].qty;
        rate[i] = rec[i].rate;
    }
    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++)
            if (ids[j] == ids[i])
                break;
        if (j < i)
            continue;
        total = 0;
        for (j = i; j < count; j++)
            if (ids[j] == ids[i])
                total += qty[j] * rate[j];
        printf("%d Total = %.2f\n", ids[i], total);
    }
}

int main(void)
{
    readFile();
    parallelBills();
    return 0;
}
