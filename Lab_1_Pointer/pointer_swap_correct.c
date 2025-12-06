// pointer_swap_correct.c
// Correct swap using pointers (pass address of variables)

#include <stdio.h>

void swap_correct(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
    printf("  [inside swap_correct] *a = %d, *b = %d\n", *a, *b);
}

int main(void)
{
    int x = 5;
    int y = 10;

    printf("Before swap_correct: x = %d, y = %d\n", x, y);
    swap_correct(&x, &y);  // pass addresses
    printf("After  swap_correct: x = %d, y = %d\n", x, y);

    return 0;
}
