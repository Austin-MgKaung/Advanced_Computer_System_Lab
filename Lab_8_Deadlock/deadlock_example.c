// deadlock_example.c
// Compile: gcc deadlock_example.c -o deadlock_example -pthread

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <unistd.h>     // sleep
#include <pthread.h>    // pthread_*

#define MAX_REPEATS 1000

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

int count = 0;

void* threadFunction(void* arg)
{
    for (int i = 0; i < MAX_REPEATS; i++) {
        // NOTE: locks mutex2 first, then mutex1
        pthread_mutex_lock(&mutex2);
        pthread_mutex_lock(&mutex1);

        count = count + 1;

        pthread_mutex_unlock(&mutex2);
        pthread_mutex_unlock(&mutex1);
    }

    return (void*)0;
}

int main(void)
{
    printf("process starting...\n");

    pthread_t thread;
    pthread_attr_t* threadAttributes = NULL;
    void* args = NULL;

    if (pthread_create(&thread, threadAttributes, threadFunction, args) != 0) {
        printf("Unable to launch thread\n");
        exit(-1);
    }

    for (int i = 0; i < MAX_REPEATS; i++) {
        // NOTE: locks mutex1 first, then mutex2 (reverse order!)
        pthread_mutex_lock(&mutex1);
        pthread_mutex_lock(&mutex2);

        count = count - 1;

        pthread_mutex_unlock(&mutex1);
        pthread_mutex_unlock(&mutex2);
    }

    void* retval;
    pthread_join(thread, &retval);

    printf("process complete...%d\n", count);
    return 0;
}
