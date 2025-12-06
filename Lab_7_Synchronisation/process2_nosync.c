// process2_nosync.c
// Process 2: shared memory, no synchronisation

#include <stdio.h>
#include <stdlib.h>     // exit
#include <string.h>     // strlen
#include <fcntl.h>      // O_* constants, shm_open
#include <sys/stat.h>   // mode constants
#include <sys/mman.h>   // mmap, munmap
#include <unistd.h>     // ftruncate, close

#define MAX_REPEATS 1000000000

int main(void)
{
    printf("hello from child process\n");   // DEBUG

    // Get file descriptor to existing shared memory object
    int fd = shm_open("shm-name", O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        printf("shm_open failed\n");
        exit(-1);
    }

    const int size = 512;
    if (ftruncate(fd, size) == -1) {
        printf("ftruncate failed\n");
        exit(-1);
    }

    int* address2 = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (address2 == MAP_FAILED) {
        printf("mmap failed\n");
        exit(-1);
    }

    // 'Consume' items: decrement
    for (int i = 0; i < MAX_REPEATS; i++) {
        int c = *address2;
        c = c - 1;
        *address2 = c;
    }

    // Tidy up
    close(fd);

    if (shm_unlink("shm-name") == -1) {
        printf("shm_unlink failed\n");
        exit(-1);
    }

    if (munmap(address2, size) == -1) {
        printf("munmap failed\n");
        exit(-1);
    }

    return 0;
}
