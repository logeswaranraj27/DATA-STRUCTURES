/* Task 4: sizeof and offsetof */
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

int main(void)
{
    showSizes();
    return 0;
}
