// pointer_basic.c
// Basic: address-of (&), dereference (*)

#include <stdio.h>

int main(void)
{
    int a = 10;          // normal int variable
    int *p = &a;         // p stores the ADDRESS of a

    printf("a value           = %d\n", a);
    printf("&a (address of a) = %p\n", (void*)&a);
    printf("p (stored addr)   = %p\n", (void*)p);
    printf("*p (value at p)   = %d\n", *p);

    // Change a through the pointer
    *p = 20;

    printf("\nAfter *p = 20;\n");
    printf("a value           = %d\n", a);
    printf("*p (value at p)   = %d\n", *p);

    return 0;
}
