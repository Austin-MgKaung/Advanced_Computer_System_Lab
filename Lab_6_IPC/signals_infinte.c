// signals_infinite.c
// Compile: gcc signals_infinite.c -o signals_infinite

#include <stdio.h>
#include <unistd.h>  // sleep

int main(void)
{
    while (1) {
        printf("Stayin' alive...\n");
        sleep(5);
    }

    return 0;
}
