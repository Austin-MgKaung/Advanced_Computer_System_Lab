// threads_no_sync.c
// Threads without synchronisation

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <pthread.h>    // pthread_*

#define MAX_REPEATS 1000   // increase to 1000000000 for timing tests

int count = 0;  // shared global variable

void* threadFunction(void* arg)
{
    for (int i = 0; i < MAX_REPEATS; i++) {
        // increment shared variable
        count = count + 1;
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

    // main thread decrements the same shared variable
    for (int j = 0; j < MAX_REPEATS; j++) {
        count = count - 1;
    }

    void* retval;
    pthread_join(thread, &retval);

    printf("Final value of count = %d\n", count);

    return 0;
}
