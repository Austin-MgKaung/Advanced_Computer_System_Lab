// shm_writer.c
// POSIX shared memory writer (Process 1)
// Compile: gcc shm_writer.c -o shm_writer -lrt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>      // shm_open, O_* flags
#include <sys/stat.h>   // mode constants
#include <sys/mman.h>   // mmap, munmap
#include <unistd.h>     // ftruncate, close

int main(void)
{
    const char *shm_name = "shm-name";
    const int size = 512;  // arbitrary size

    // Open or create shared memory object
    int fd = shm_open(shm_name, O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("shm_open failed");
        exit(EXIT_FAILURE);
    }

    // Set size of shared memory object
    if (ftruncate(fd, size) == -1) {
        perror("ftruncate failed");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Map shared memory into this process
    void *address = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (address == MAP_FAILED) {
        perror("mmap failed");
        close(fd);
        exit(EXIT_FAILURE);
    }

    // Write message
    const char *message = "hello other process";
    strcpy((char *)address, message);

    printf("Writer: wrote message \"%s\" into shared memory\n", message);

    // Clean up (note: we do NOT shm_unlink here)
    if (munmap(address, size) == -1) {
        perror("munmap failed");
        close(fd);
        exit(EXIT_FAILURE);
    }

    if (close(fd) == -1) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}
