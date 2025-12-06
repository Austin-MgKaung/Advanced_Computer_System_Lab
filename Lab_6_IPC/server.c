// server.c
// Simple Unix domain socket server
// Compile: gcc server.c -o server

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/un.h>      // sockaddr_un
#include <sys/socket.h>  // socket, bind, listen, accept
#include <unistd.h>      // read, write, close, unlink

#define BACKLOG 5
#define SOCKET_NAME "./my-socket"
#define BUFFER_LENGTH 64

int main(void)
{
    int socket_fd, client_fd;
    struct sockaddr_un addr;
    char out_message[BUFFER_LENGTH];
    char in_message[BUFFER_LENGTH];

    // Create server socket
    socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Remove any old socket file (prevents bind error if file exists)
    unlink(SOCKET_NAME);

    // Bind socket to a file system path
    memset(&addr, 0, sizeof(struct sockaddr_un));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, SOCKET_NAME, sizeof(addr.sun_path) - 1);

    if (bind(socket_fd, (struct sockaddr *)&addr, sizeof(struct sockaddr_un)) == -1) {
        perror("bind failed");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connection
    if (listen(socket_fd, BACKLOG) == -1) {
        perror("listen failed");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server: waiting for a client to connect...\n");

    // Accept a single connection
    client_fd = accept(socket_fd, NULL, NULL);
    if (client_fd == -1) {
        perror("accept failed");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // Send message to client
    printf("Enter server message: ");
    if (scanf("%63s", out_message) != 1) {
        fprintf(stderr, "scanf failed\n");
        close(client_fd);
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    int bytesWritten = write(client_fd, out_message, strlen(out_message));
    if (bytesWritten != (int)strlen(out_message)) {
        perror("write failed");
        close(client_fd);
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // Receive reply from client
    int bytesRead = read(client_fd, in_message, BUFFER_LENGTH - 1);
    if (bytesRead == -1) {
        perror("read failed");
        close(client_fd);
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    in_message[bytesRead] = '\0'; // null-terminate
    printf("Client replies: %s\n", in_message);

    // Tidy up
    if (close(client_fd) == -1) {
        perror("close(client_fd) failed");
    }

    if (close(socket_fd) == -1) {
        perror("close(socket_fd) failed");
    }

    // Remove socket file
    unlink(SOCKET_NAME);

    return 0;
}
