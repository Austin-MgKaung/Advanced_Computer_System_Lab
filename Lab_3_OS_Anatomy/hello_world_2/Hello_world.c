#define _GNU_SOURCE
#include <unistd.h>
#include <sys/syscall.h>
#include <string.h> // for strlen

int main(){
    const char* msg = "Hello world from syscall!\n";
     syscall(__NR_write, STDOUT_FILENO, msg, strlen(msg));
return 0;
}