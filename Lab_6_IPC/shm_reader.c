// shm_reader.c
// POSIX shared memory reader (Process 2)
// Compile: gcc shm_reader.c -o shm_reader -lrt

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>      // shm_open, O_* flags
#include <sys/stat.h>   // mode constants
#include <sys/mman.h>   // mmap, munmap, shm_unlink
#include <unistd.h>     // ftruncate, close

int main(void)
{
    const char *shm_name = "shm-name";
    const int size = 512;

    // Open existing shared memory object
    int fd = shm_open(shm_name, O_RDWR, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("shm_open failed");
        exit(EXIT_FAILURE);
    }

    // Ensure it has the right size (lab does this with ftruncate again)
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

    // Copy message out
    char message[size];
    strcpy(message, (char *)address);

    printf("Reader: message = \"%s\"\n", message);

    // Clean up: unlink shared memory so it is removed
    if (shm_unlink(shm_name) == -1) {
        perror("shm_unlink failed");
        // continue anyway
    }

    if (munmap(address, size) == -1) {
        perror("munmap failed");
    }

    if (close(fd) == -1) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}
