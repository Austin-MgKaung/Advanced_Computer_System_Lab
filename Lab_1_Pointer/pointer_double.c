// pointer_double.c
// Pointer to pointer: function allocates memory and returns it via int**

#include <stdio.h>
#include <stdlib.h>

// Function that allocates an int and returns via p_out
void allocate_int(int **p_out)
{
    *p_out = malloc(sizeof(int));
    if (*p_out == NULL) {
        perror("malloc failed");
        exit(1);
    }

    **p_out = 42;  // set allocated int value
}

int main(void)
{
    int *ptr = NULL;

    allocate_int(&ptr);  // pass address of our pointer (int**)

    printf("Value allocated = %d\n", *ptr);
    printf("Address stored in ptr = %p\n", (void*)ptr);

    free(ptr);
    return 0;
}
