#include <stdio.h>
#include <stdlib.h>     // exit
#include <unistd.h>     // fork, sleep, scanf
#include <sys/wait.h>   // waitpid, WEXITSTATUS

int main(void) {
    printf("Hello from parent\n");

    pid_t pid = fork();

    if (pid != 0) {  // parent
        printf("Hello again from parent\n");

        // sleep(60); 

        int childStatus;
        waitpid(pid, &childStatus, 0);
        printf("Parent terminating with child return %d\n",
               WEXITSTATUS(childStatus));
    } else {         // child
        printf("Hello from child\n");
        int dummy;
        scanf("%d", &dummy);   // wait for you to type something + ENTER
        printf("Child terminating\n");
        exit(37);              // child’s exit code
    }

    return 0;
}
