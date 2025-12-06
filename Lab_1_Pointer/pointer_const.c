// pointer_const.c
// const with pointers: "pointer to const int" vs "const pointer"

#include <stdio.h>

int main(void)
{
    int a = 10;
    int b = 20;

    // 1) pointer to const int:
    //    - cannot change the VALUE through this pointer
    //    - but pointer can point to a different variable
    const int *p1 = &a;
    printf("p1 points to a = %d\n", *p1);

    // *p1 = 15;  // ❌ NOT allowed: value is const via p1
    p1 = &b;      // ✅ allowed: pointer itself can change
    printf("p1 now points to b = %d\n", *p1);

    // 2) const pointer to int:
    //    - can change the VALUE
    //    - pointer must always point to the same variable
    int *const p2 = &a;
    printf("\np2 points to a = %d\n", *p2);

    *p2 = 99;     // ✅ allowed: change value of a via p2
    printf("after *p2 = 99, a = %d\n", a);

    // p2 = &b;   // ❌ NOT allowed: p2 itself is const (cannot repoint)

    // 3) const pointer to const int:
    //    - cannot change value
    //    - cannot change pointer
    const int *const p3 = &a;
    printf("\np3 points to a = %d (both pointer and value const via p3)\n", *p3);

    // *p3 = 100;  // ❌ not allowed
    // p3 = &b;    // ❌ not allowed

    return 0;
}
