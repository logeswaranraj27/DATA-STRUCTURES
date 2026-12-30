/* Task 9: sizes for 10, 1000, 10000 records (overwrites mess.txt here) */
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#define MAX 100000

struct MealRecord {
    int id;
    char name[30];
    char meal;
    int qty;
    float rate;
};
struct MealRecord rec[MAX];
int count = 0;
int bad = 0;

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
            { printf("Malformed line %d\n", no); bad++; }
        else
            rec[count++] = r;
    }
    fclose(fp);
    printf("Records read: %d\n", count);
}

void makeFile(int n)
{
    int i;
    FILE *fp = fopen("mess.txt", "w");
    if (fp == NULL)
        return;
    for (i = 0; i < n; i++)
        fprintf(fp, "%d S%d %c %d %d\n", 100 + i % 100, i % 100,
                "BLD"[i % 3], 1 + i % 3, 30 + 10 * (i % 3));
    fclose(fp);
}

int main(void)
{
    int n;
    for (n = 10; n <= 10000; n *= n < 1000 ? 100 : 10) {
        makeFile(n);
        bad = 0;
        readFile();
        printf("n=%d rejected=%d structs=%zu parallel=%zu bytes\n\n", n, bad,
               count * sizeof(struct MealRecord),
               count * (2 * sizeof(int) + sizeof(float)));
    }
    return 0;
}
