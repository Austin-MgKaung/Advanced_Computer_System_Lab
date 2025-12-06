#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void* threadFunction(void* arg)
{
    // Thread does nothing and returns immediately
    return NULL;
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

    // This is the main thread’s ID
    printf("thread ID (main) = %lu\n", pthread_self());

    // No join, program can exit immediately
    return 0;
}
