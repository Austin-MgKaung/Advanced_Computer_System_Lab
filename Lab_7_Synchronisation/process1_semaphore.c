// process1_semaphore.c
// Process 1 + POSIX semaphore synchronisation

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <string.h>     // strcpy
#include <fcntl.h>      // O_* constants, shm_open
#include <sys/stat.h>   // mode constants
#include <sys/mman.h>   // mmap, munmap
#include <unistd.h>     // ftruncate, close, fork, execv
#include <sys/wait.h>   // waitpid
#include <semaphore.h>  // sem_*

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
        char* args[] = { "./process-2", "arg1", NULL };
        execv("./process-2", args);
        perror("execv failed");
        exit(-1);
    }

    // Create named POSIX semaphore - initially 0
    sem_t* mySemaphore = sem_open("my-semaphore-file",
                                  O_CREAT | O_RDWR,
                                  S_IRUSR | S_IWUSR,
                                  0);
    if (mySemaphore == SEM_FAILED) {
        printf("sem_open failed\n");
        exit(-1);
    }

    // Initial post so someone can proceed
    sem_post(mySemaphore);

    // Shared memory setup
    int fd = shm_open("shm-name", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        printf("shm_open failed\n");
        exit(-1);
    }

    const int size = 512;
    if (ftruncate(fd, size) == -1) {
        printf("ftruncate failed\n");
        exit(-1);
    }

    int* address = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (address == MAP_FAILED) {
        printf("mmap failed\n");
        exit(-1);
    }

    // Initialise count to zero
    sem_wait(mySemaphore);
    *address = 0;
    sem_post(mySemaphore);

    // 'Produce' items
    for (int i = 0; i < MAX_REPEATS; i++) {
        sem_wait(mySemaphore);
        int c = *address;
        c = c + 1;
        *address = c;
        sem_post(mySemaphore);
    }

    // Wait for child to finish
    int childStatus;
    waitpid(childPID, &childStatus, 0);

    // Print final value
    printf("Final value of shared variable = %d\n", *address);

    // Tidy up
    close(fd);

    if (shm_unlink("shm-name") == -1) {
        printf("shm_unlink failed\n");
        exit(-1);
    }

    if (munmap(address, size) == -1) {
        printf("munmap failed\n");
        exit(-1);
    }

    if (sem_close(mySemaphore) == -1) {
        printf("sem_close failed\n");
        exit(-1);
    }

    if (sem_unlink("my-semaphore-file") == -1) {
        printf("sem_unlink failed\n");
        exit(-1);
    }

    return 0;
}
