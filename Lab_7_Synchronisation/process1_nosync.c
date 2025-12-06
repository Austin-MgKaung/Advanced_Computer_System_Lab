// process1_nosync.c
// Process 1: shared memory, no synchronisation

#include <stdio.h>
#include <stdlib.h>     // exit
#include <string.h>     // strcpy
#include <fcntl.h>      // O_* constants, shm_open
#include <sys/stat.h>   // mode constants
#include <sys/mman.h>   // mmap, munmap
#include <unistd.h>     // ftruncate, close, fork, execv
#include <sys/wait.h>   // waitpid

#define MAX_REPEATS 1000000000

int main(void)
{
    // fork child process
    pid_t childPID = fork();
    if (childPID == -1) {
        perror("fork failed");
        exit(-1);
    }

    if (childPID == 0) {
        // child: run process-2
        char* args[] = { "./process-2", "arg1", NULL };
        execv("./process-2", args);
        perror("execv failed");
        exit(-1);
    }

    // Get file descriptor to zero-length shared memory object
    int fd = shm_open("shm-name", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        printf("shm_open failed\n");
        exit(-1);
    }

    // Extend size of file
    const int size = 512;    // arbitrary
    if (ftruncate(fd, size) == -1) {
        printf("ftruncate failed\n");
        exit(-1);
    }

    // Map fd to memory region
    int* address = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (address == MAP_FAILED) {
        printf("mmap failed\n");
        exit(-1);
    }

    // Initialise counter
    *address = 0;

    // 'Produce' items: increment
    for (int i = 0; i < MAX_REPEATS; i++) {
        int c = *address;
        c = c + 1;
        *address = c;
    }

    // Wait for child process to terminate
    int childStatus;
    waitpid(childPID, &childStatus, 0);

    // Print final value of counter
    printf("Final value of shared variable = %d\n", *address);

    // Tidy up
    close(fd);

    if (munmap(address, size) == -1) {
        printf("munmap failed\n");
        exit(-1);
    }

    // NOTE: shm_unlink is done in child in this no-sync version

    return 0;
}
