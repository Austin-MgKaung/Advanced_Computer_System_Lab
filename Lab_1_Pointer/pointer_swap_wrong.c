// pointer_swap_wrong.c
// Shows that normal parameters are copies (no real swap)

#include <stdio.h>

void swap_wrong(int a, int b)
{
    int tmp = a;
    a = b;
    b = tmp;
    printf("  [inside swap_wrong] a = %d, b = %d\n", a, b);
}

int main(void)
{
    int x = 5;
    int y = 10;

    printf("Before swap_wrong: x = %d, y = %d\n", x, y);
    swap_wrong(x, y);
    printf("After  swap_wrong: x = %d, y = %d (unchanged!)\n", x, y);

    return 0;
}
