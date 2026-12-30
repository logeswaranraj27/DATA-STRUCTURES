/* Task 11: time both layouts, average of 10 runs */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define M 100000
struct MealRecord { int id; char name[30]; char meal; int qty; float rate; };
struct MealRecord rec[M];
int ids[M], qty[M];
float rate[M], total[100];
/* same method for both: one total per student id */
void billStruct(int n)
{
    int i;
    for (i = 0; i < n; i++)
        total[rec[i].id] += rec[i].qty * rec[i].rate;
}
void billParallel(int n)
{
    int i;
    for (i = 0; i < n; i++)
        total[ids[i]] += qty[i] * rate[i];
}
double timeIt(void (*f)(int), int n)
{
    int r;
    clock_t s = clock();
    for (r = 0; r < 1000; r++)       /* 1000 repeats per run */
        f(n);
    return (double)(clock() - s) / CLOCKS_PER_SEC / 1000;
}
int main(void)
{
    int i, n, r;
    for (i = 0; i < M; i++) {
        rec[i].id = ids[i] = i % 100;
        rec[i].qty = qty[i] = 1 + i % 3;
        rec[i].rate = rate[i] = 30;
    }
    printf("n        struct(s)     parallel(s)\n");
    for (n = 1000; n <= M; n *= 10) {
        double a = 0, b = 0;
        for (r = 0; r < 10; r++) {
            a += timeIt(billStruct, n);
            b += timeIt(billParallel, n);
        }
        printf("%-8d %.9f   %.9f\n", n, a / 10, b / 10);
    }
    return 0;
}
