// pointer_dynamic.c
// Dynamic allocation with malloc/free

#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n = 5;
    int *arr = malloc(n * sizeof(int)); // allocate array of 5 ints

    if (arr == NULL) {
        perror("malloc failed");
        return 1;
    }

    // Fill array
    for (int i = 0; i < n; i++) {
        arr[i] = (i + 1) * 10;
    }

    // Print array using pointer arithmetic
    printf("Dynamic array contents:\n");
    for (int i = 0; i < n; i++) {
        printf("  arr[%d] = %d (address %p)\n",
               i, *(arr + i), (void*)(arr + i));
    }

    // Always free what you malloc
    free(arr);

    return 0;
}
