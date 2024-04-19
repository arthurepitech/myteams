#include "include/client_functions.h"

void receive_from_server(int sockfd)
{
    char buffer[1024];
    int bytes_received;

    bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        perror("Failed to receive data from server");
    } else if (bytes_received == 0) {
        printf("Server has closed the connection\n");
    } else {
        buffer[bytes_received] = '\0';  // Null-terminate the string
        printf("%s\n", buffer);
    }
}

int setup_connection(int port)
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Cannot create socket");
        return -1;
    }
    return sockfd;
}
