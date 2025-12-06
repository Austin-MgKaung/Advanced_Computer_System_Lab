// process2_semaphore.c
// Process 2 + POSIX semaphore synchronisation

#include <stdio.h>      // printf
#include <stdlib.h>     // exit
#include <string.h>     // strlen
#include <fcntl.h>      // O_* constants, shm_open
#include <sys/stat.h>   // mode constants
#include <sys/mman.h>   // mmap, munmap
#include <unistd.h>     // ftruncate, close
#include <semaphore.h>  // sem_*

#define MAX_REPEATS 1000000000

int main(void)
{
    printf("hello from child process\n");   // DEBUG

    // Open named semaphore
    sem_t* mySemaphore = sem_open("my-semaphore-file", O_CREAT | O_RDWR);
    if (mySemaphore == SEM_FAILED) {
        printf("sem_open failed (child)\n");
        exit(-1);
    }

    // Shared memory
    int fd = shm_open("shm-name", O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        printf("shm_open failed (child)\n");
        exit(-1);
    }

    const int size = 512;
    if (ftruncate(fd, size) == -1) {
        printf("ftruncate failed (child)\n");
        exit(-1);
    }

    int* address2 = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (address2 == MAP_FAILED) {
        printf("mmap failed (child)\n");
        exit(-1);
    }

    // 'Consume' items
    for (int i = 0; i < MAX_REPEATS; i++) {
        sem_wait(mySemaphore);
        int c = *address2;
        c = c - 1;
        *address2 = c;
        sem_post(mySemaphore);
    }

    // Tidy up
    close(fd);

    if (munmap(address2, size) == -1) {
        printf("munmap failed (child)\n");
        exit(-1);
    }

    if (sem_close(mySemaphore) == -1) {
        printf("sem_close failed (child)\n");
        exit(-1);
    }

    return 0;
}
