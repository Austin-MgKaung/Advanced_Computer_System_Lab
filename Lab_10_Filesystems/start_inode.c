// stat_inode.c
// Show i-node number, file size, and allocated blocks for "my-file.txt"

#include <stdio.h>
#include <sys/stat.h>
#include <stdlib.h>

int main(void)
{
    struct stat statBuffer;

    // Make sure "my-file.txt" exists in this directory
    if (stat("my-file.txt", &statBuffer) == -1) {
        perror("stat failed");
        return 1;
    }

    printf("i-node number of file        = %lld\n", (long long)statBuffer.st_ino);
    printf("total file size (in bytes)   = %lld\n", (long long)statBuffer.st_size);
    printf("no. of allocated blocks      = %lld\n", (long long)statBuffer.st_blocks);

    return 0;
}
