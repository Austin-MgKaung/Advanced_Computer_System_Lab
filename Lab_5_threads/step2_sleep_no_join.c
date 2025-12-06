#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>   // sleep

void* threadFunction(void* arg)
{
    sleep(10);  // pretend to do work
    printf("bye-bye from thread (no join version)\n");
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

    printf("thread ID (main) = %lu\n", pthread_self());

    // main returns immediately → process ends → thread is killed
    return 0;
}
