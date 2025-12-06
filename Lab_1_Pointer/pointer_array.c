// pointer_array.c
// Arrays and pointers: arr[i] == *(arr + i)

#include <stdio.h>

int main(void)
{
    int arr[5] = {10, 20, 30, 40, 50};
    int *p = arr;  // same as &arr[0]

    printf("Array elements using arr[i]:\n");
    for (int i = 0; i < 5; i++) {
        printf("  arr[%d] = %d\n", i, arr[i]);
    }

    printf("\nArray elements using *(p + i):\n");
    for (int i = 0; i < 5; i++) {
        printf("  *(p + %d) = %d\n", i, *(p + i));
    }

    printf("\nAddresses:\n");
    for (int i = 0; i < 5; i++) {
        printf("  &arr[%d] = %p, (p + %d) = %p\n",
               i, (void*)&arr[i], i, (void*)(p + i));
    }

    return 0;
}
