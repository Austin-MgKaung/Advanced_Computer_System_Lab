// signals_custom_handler.c
// Compile: gcc signals_custom_handler.c -o signals_custom_handler

#include <stdio.h>
#include <unistd.h>  // sleep
#include <signal.h>  // signal
#include <stdlib.h>  // exit

void (*oldHandler)(int);

void newHandler(int sig)
{
    printf("...farewell! (caught signal %d)\n", sig);
    exit(0);
}

int main(void)
{
    // Set new handler for SIGINT (Ctrl + C)
    oldHandler = signal(SIGINT, newHandler);
    if (oldHandler == SIG_ERR) {
        perror("unable to set new handler");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Stayin' alive...\n");
        sleep(5);
    }

    return 0;
}
