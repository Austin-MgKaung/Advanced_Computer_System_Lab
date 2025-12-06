#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>   // sleep

void* threadFunction(void* arg)
{
    sleep(10);
    printf("bye-bye from thread (join version)\n");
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

    // Wait until the created thread finishes
    pthread_join(thread, NULL);

    printf("main: thread has finished, now exiting program\n");
    return 0;
}
