/* Task 1: Read records */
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

int main(void)
{
    readFile();
    return 0;
}
