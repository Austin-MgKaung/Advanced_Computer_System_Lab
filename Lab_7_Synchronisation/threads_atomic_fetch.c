// threads_atomic_fetch.c
// Threads with GCC atomic operations synchronisation

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <pthread.h>    // pthread_*

#define MAX_REPEATS 1000000000   // as in the lab for timing

int count = 0;  // shared global variable

void* threadFunction(void* arg)
{
    for (int i = 0; i < MAX_REPEATS; i++) {
        __atomic_fetch_add(&count, 1, __ATOMIC_ACQ_REL);
    }

    return (void*)0;
}

int main(void)
{
    pthread_t thread;
    pthread_attr_t* threadAttributes = NULL;
    void* args = NULL;

    if (pthread_create(&thread, threadAttributes, threadFunction, args) != 0) {
        printf("Unable to launch thread\n");
        exit(-1);
    }

    for (int j = 0; j < MAX_REPEATS; j++) {
        __atomic_fetch_sub(&count, 1, __ATOMIC_ACQ_REL);
    }

    void* retval;
    pthread_join(thread, &retval);

    printf("Final value of count = %d\n", count);

    return 0;
}
