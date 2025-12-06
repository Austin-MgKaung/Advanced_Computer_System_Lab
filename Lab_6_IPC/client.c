// client.c
// Simple Unix domain socket client
// Compile: gcc client.c -o client

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/un.h>      // sockaddr_un
#include <sys/socket.h>  // socket, connect
#include <unistd.h>      // read, write, close

#define SOCKET_NAME "./my-socket"
#define BUFFER_LENGTH 64

int main(void)
{
    int socket_fd2;
    struct sockaddr_un addr2;
    char in_message[BUFFER_LENGTH];
    char out_message[BUFFER_LENGTH];

    // Create client socket
    socket_fd2 = socket(AF_UNIX, SOCK_STREAM, 0);
    if (socket_fd2 == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&addr2, 0, sizeof(struct sockaddr_un));
    addr2.sun_family = AF_UNIX;
    strncpy(addr2.sun_path, SOCKET_NAME, sizeof(addr2.sun_path) - 1);

    // Connect to server
    if (connect(socket_fd2, (struct sockaddr *)&addr2, sizeof(struct sockaddr_un)) == -1) {
        perror("connect failed");
        close(socket_fd2);
        exit(EXIT_FAILURE);
    }

    // Receive message from server
    int bytesRead = read(socket_fd2, in_message, BUFFER_LENGTH - 1);
    if (bytesRead == -1) {
        perror("read failed");
        close(socket_fd2);
        exit(EXIT_FAILURE);
    }

    in_message[bytesRead] = '\0';
    printf("Server says: %s\n", in_message);

    // Send reply to server
    printf("Enter client message: ");
    if (scanf("%63s", out_message) != 1) {
        fprintf(stderr, "scanf failed\n");
        close(socket_fd2);
        exit(EXIT_FAILURE);
    }

    printf("Client outbound message = %s\n", out_message);

    int bytesWritten = write(socket_fd2, out_message, strlen(out_message));
    if (bytesWritten != (int)strlen(out_message)) {
        perror("write failed");
        close(socket_fd2);
        exit(EXIT_FAILURE);
    }

    // Tidy up
    if (close(socket_fd2) == -1) {
        perror("close failed");
        exit(EXIT_FAILURE);
    }

    return 0;
}
