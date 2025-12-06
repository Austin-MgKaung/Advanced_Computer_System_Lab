// deadlock_fixed.c
// Compile: gcc deadlock_fixed.c -o deadlock_fixed -pthread

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_REPEATS 1000

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

int count = 0;

void* threadFunction(void* arg)
{
    for (int i = 0; i < MAX_REPEATS; i++) {
        // FIX: lock order matches main (mutex1 then mutex2)
        pthread_mutex_lock(&mutex1);
        pthread_mutex_lock(&mutex2);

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
        // Same lock order as threadFunction
        pthread_mutex_lock(&mutex1);
        pthread_mutex_lock(&mutex2);

        count = count - 1;

        pthread_mutex_unlock(&mutex2);
        pthread_mutex_unlock(&mutex1);
    }

    void* retval;
    pthread_join(thread, &retval);

    printf("process complete...%d\n", count);
    return 0;
}
