#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>   // sleep

void* threadFunction(void* arg)
{
    sleep(2);
    printf("bye-bye from thread (wrong return version)\n");

    long i = 63;          // value we pretend to return
    void* p = (void*)&i;  // ❌ WRONG: pointer to local variable on stack

    return p;             // return pointer as void*
}

int main(void)
{
    pthread_t thread;
    void* args = NULL;

    if (pthread_create(&thread, NULL, threadFunction, args) != 0) {
        printf("Unable to launch thread\n");
        exit(-1);
    }

    printf("thread ID (main) = %lu\n", pthread_self());

    void* retval;
    pthread_join(thread, &retval);   // get thread return pointer

    long j = (long)retval;           // interpret pointer as long
    printf("thread returned %ld  (as pointer %p)\n", j, retval);

    return 0;
}