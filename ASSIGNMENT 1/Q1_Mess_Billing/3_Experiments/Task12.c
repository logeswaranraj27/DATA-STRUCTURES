/* Task 12: three member orders */
#include <stdio.h>
struct A { int id; char name[30]; char meal; int qty; float rate; };
struct B { char meal; int id; char name[30]; int qty; float rate; };
struct C { int id; int qty; float rate; char name[30]; char meal; };
int main(void)
{
    printf("id,name,meal,qty,rate : %zu\n", sizeof(struct A));
    printf("meal,id,name,qty,rate : %zu\n", sizeof(struct B));
    printf("id,qty,rate,name,meal : %zu\n", sizeof(struct C));
    return 0;
}
