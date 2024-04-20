/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main
*/

#include "../include/client_functions.h"

int main(int ac, char **av)
{
    int port;
    int sockfd;
    struct sockaddr_in server_addr;
    char *buffer;
    size_t buffer_size = 1024;

    if (ac != 3 && strcmp(av[1], "-help") != 0) {
        fprintf(stderr, "Usage: %s <ip> <port>\n", av[0]);
        return 84;
    } else if (ac == 2 && strcmp(av[1], "-help") == 0) {
        printf("USAGE: %s ip port\n", av[0]);
        return 0;
    }
    port = atoi(av[2]);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(av[1]);
    if (port <= 0) {
        fprintf(stderr, "Please provide a valid port number.\n");
        return 84;
    }
    sockfd = setup_connection();
    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (sockfd < 0)
        return 84;
    buffer = malloc(buffer_size);
    if (!buffer) {
        perror("Failed to allocate memory");
        close(sockfd);
        return 84;
    }
    fd_set read_fds;
    int max_fd = sockfd + 1;
    FD_ZERO(&read_fds);
    FD_SET(STDIN_FILENO, &read_fds);
    FD_SET(sockfd, &read_fds);
    while (sockfd > 0) {
        FD_ZERO(&read_fds);
        FD_SET(STDIN_FILENO, &read_fds);  // Standard input for user commands
        FD_SET(sockfd, &read_fds);        // Socket file descriptor for server messages

        if (select(max_fd, &read_fds, NULL, NULL, NULL) < 0) {
            perror("Select failed");
            break;
        }
        if (FD_ISSET(STDIN_FILENO, &read_fds)) {
            if (getline(&buffer, &buffer_size, stdin) == -1)
                break;
            handle_command(sockfd, buffer, read_fds);
        }
    }
    free(buffer);
    close(sockfd);
    return 0;
}
