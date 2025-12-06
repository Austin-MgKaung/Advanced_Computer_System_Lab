// signals_raise.c
// Compile: gcc signals_raise.c -o signals_raise

#include <stdio.h>
#include <unistd.h>  // sleep
#include <signal.h>  // signal, raise
#include <stdlib.h>  // exit

void (*oldHandler)(int);

void newHandler(int sig)
{
    printf("...farewell! (caught signal %d via raise)\n", sig);
    exit(0);
}

int main(void)
{
    oldHandler = signal(SIGINT, newHandler);
    if (oldHandler == SIG_ERR) {
        perror("unable to set new handler");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Stayin' alive...\n");
        sleep(2);

        // Explicitly generate SIGINT in this process
        printf("Raising SIGINT inside the program\n");
        raise(SIGINT);
    }

    return 0;
}
