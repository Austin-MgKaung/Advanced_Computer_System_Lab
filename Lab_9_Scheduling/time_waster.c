// time_waster.c
// Simple CPU-bound program for the Scheduling (nice) lab

#include <stdio.h>

int main(void)
{
    int count = 0;

    for (int i = 0; i < 1000000000; i++) {
        count += 3;
    }

    printf("...bye\n");
    return 0;
}
