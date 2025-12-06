#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>   // sleep

void* threadFunction(void* arg)
{
    sleep(2);
    printf("bye-bye from thread (correct return version)\n");

    long i = 63;         // value to return
    void* p = (void*)i;  // ✅ store the VALUE in the pointer

    return p;            // return value via void*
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
    pthread_join(thread, &retval);   // wait and get thread result

    long j = (long)retval;           // cast pointer-sized value back to long
    printf("thread returned %ld  (as pointer %p)\n", j, retval);

    return 0;
}
