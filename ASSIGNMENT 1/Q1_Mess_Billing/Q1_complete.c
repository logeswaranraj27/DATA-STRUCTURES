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


void printRecords(void)
{
    int i;
    printf("%-5s %-10s %-4s %-4s %s\n", "ID", "Name", "Meal", "Qty", "Rate");
    for (i = 0; i < count; i++)
        printf("%-5d %-10s %-4c %-4d %.2f\n", rec[i].id, rec[i].name,
               rec[i].meal, rec[i].qty, rec[i].rate);
}

void bills(void)
{
    int i, j, best = -1;
    float total, max = 0;
    for (i = 0; i < count; i++) {
        for (j = 0; j < i; j++)        /* student already billed? */
            if (rec[j].id == rec[i].id)
                break;
        if (j < i)
            continue;
        total = 0;
        for (j = i; j < count; j++)
            if (rec[j].id == rec[i].id)
                total += rec[j].qty * rec[j].rate;
        printf("%d %-10s Total = %.2f\n", rec[i].id, rec[i].name, total);
        if (best == -1 || total > max) {
            max = total;
            best = i;
        }
    }
    if (best != -1)
        printf("Highest: %s (%.2f)\n", rec[best].name, max);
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


void showSizes(void)
{
    printf("char=%zu int=%zu float=%zu double=%zu\n", sizeof(char),
           sizeof(int), sizeof(float), sizeof(double));
    printf("MealRecord=%zu\n", sizeof(struct MealRecord));
    printf("offsets: id=%zu name=%zu meal=%zu qty=%zu rate=%zu\n",
           offsetof(struct MealRecord, id), offsetof(struct MealRecord, name),
           offsetof(struct MealRecord, meal), offsetof(struct MealRecord, qty),
           offsetof(struct MealRecord, rate));
}

void task1(void)
{
    readFile();
}

void task2(void)
{
    readFile();
    printRecords();
    bills();
}

void task3(void)
{
    readFile();
    parallelBills();
}

void task4(void)
{
    showSizes();
}

int main(void)
{
    printf("\n--- Task 1 ---\n");
    task1();
    printf("\n--- Task 2 ---\n");
    task2();
    printf("\n--- Task 3 ---\n");
    task3();
    printf("\n--- Task 4 ---\n");
    task4();
    return 0;
}
