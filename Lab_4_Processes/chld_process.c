#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    printf("In child: args = %s, %s\n", argv[0], argv[1]);

    pid_t childPID  = getpid();
    pid_t parentPID = getppid();

    printf("Hello from new child process %d with parent %d\n",
           childPID, parentPID);

    sleep(10);  // so you can see it in htop

    return 63;  // unusual return code on purpose
}
