/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main_loop
*/

#include "../include/client_info.h"

void end_client(client_t *client)
{
    close(client->sockfd);
    free(client->buffer);
    exit(0);
}

void main_loop(client_t *client)
{
    int max_fd = client->sockfd + 1;
    fd_set current_fds;

    FD_SET(STDIN_FILENO, &client->read_fds);
    FD_SET(client->sockfd, &client->read_fds);
    while (1) {
        if (client->is_logged == false)
            break;
        current_fds = client->read_fds;
        if (select(max_fd, &current_fds, NULL, NULL, NULL) < 0) {
            perror("Select error");
            break;
        }
        if (FD_ISSET(STDIN_FILENO, &current_fds)) {
            if (getline(&client->buffer, &client->buffer_size, stdin) == -1)
                break;
            command_handler(client);
        }
    }
    end_client(client);
}
