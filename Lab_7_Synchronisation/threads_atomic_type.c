// threads_atomic_type.c
// Threads with _Atomic data type synchronisation (C11)

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <pthread.h>    // pthread_*
#include <stdatomic.h>  // _Atomic

#define MAX_REPEATS 1000000000   // as in the lab

_Atomic int count = 0;  // atomic shared variable

void* threadFunction(void* arg)
{
    for (int i = 0; i < MAX_REPEATS; i++) {
        count++;    // atomic increment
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
        count--;    // atomic decrement
    }

    void* retval;
    pthread_join(thread, &retval);

    printf("Final value of count = %d\n", count);

    return 0;
}
