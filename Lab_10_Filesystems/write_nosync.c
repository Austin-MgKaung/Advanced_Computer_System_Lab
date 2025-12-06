// write_nosync.c
// Write 1,000,000 bytes to "my-file.txt" using buffered writes (no O_SYNC)

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>      // open, O_* flags
#include <sys/stat.h>   // S_IRUSR, S_IWUSR
#include <sys/types.h>
#include <sys/mman.h>   // not used here but OK
#include <unistd.h>     // write, close
#include <string.h>     // memset

// Change this to 4096, 1024, etc. to test different buffer sizes
#define BUFFER_SIZE     4096
#define TOTAL_BYTES     1000000

int main(void)
{
    size_t bufferSize = BUFFER_SIZE;
    char *buffer = malloc(bufferSize);
    if (buffer == NULL) {
        perror("malloc failed");
        return 1;
    }

    // Fill buffer with some data (not strictly necessary, but nicer)
    memset(buffer, 'A', bufferSize);

    // Open flags: create file if needed, write-only, default buffered I/O
    int openFlags = O_CREAT | O_WRONLY;
    int fd = open("my-file.txt", openFlags, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("open failed");
        free(buffer);
        return 1;
    }

    size_t numberOfBytes = TOTAL_BYTES;
    size_t noBytesWritten = 0;

    while (noBytesWritten < numberOfBytes) {
        size_t remaining = numberOfBytes - noBytesWritten;
        size_t chunk = (remaining < bufferSize) ? remaining : bufferSize;

        ssize_t written = write(fd, buffer, chunk);
        if (written == -1) {
            perror("write failed");
            close(fd);
            free(buffer);
            return 1;
        }

        noBytesWritten += (size_t)written;
    }

    // Tidy up
    if (close(fd) == -1) {
        perror("close failed");
    }

    free(buffer);
    return 0;
}
