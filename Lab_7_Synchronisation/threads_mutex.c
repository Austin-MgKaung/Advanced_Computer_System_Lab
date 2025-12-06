// threads_mutex.c
// Threads with mutex synchronisation

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <pthread.h>    // pthread_*

#define MAX_REPEATS 1000   // use 1000000000 for timing tests

int count = 0;  // shared global variable

// global mutex
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* threadFunction(void* arg)
{
    for (int i = 0; i < MAX_REPEATS; i++) {
        pthread_mutex_lock(&mutex);
        count = count + 1;
        pthread_mutex_unlock(&mutex);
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
        pthread_mutex_lock(&mutex);
        count = count - 1;
        pthread_mutex_unlock(&mutex);
    }

    void* retval;
    pthread_join(thread, &retval);

    printf("Final value of count = %d\n", count);

    pthread_mutex_destroy(&mutex);

    return 0;
}
