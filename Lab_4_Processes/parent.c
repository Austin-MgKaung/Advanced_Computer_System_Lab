#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // fork, getpid
#include <sys/wait.h>   // waitpid, WEXITSTATUS

int main(void) {
    pid_t parentPID = getpid();
    printf("Hello from parent with PID = %d\n", parentPID);

    pid_t pid = fork();

    if (pid == 0) {
        char *args[] = {"./child-process", "arg1", NULL};
        execv("./child-process", args);

        // If we reach here, execv failed:
        printf("oh-oh, execv returned! That should never happen.\n");
        exit(1);
    }

    printf("Child spawned\n");

    int childStatus;
    waitpid(pid, &childStatus, 0);
    printf("Parent terminating with child return %d\n",
           WEXITSTATUS(childStatus));

    return 0;
}
