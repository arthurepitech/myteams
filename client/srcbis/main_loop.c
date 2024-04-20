/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main_loop
*/

#include "../include/client_info.h"

void main_loop(client_t *client)
{
    int max_fd = client->sockfd + 1;
    FD_SET(STDIN_FILENO, &client->read_fds);
    FD_SET(client->sockfd, &client->read_fds);

    while (client->sockfd > 0) {
        fd_set current_fds = client->read_fds;
        if (select(max_fd, &current_fds, NULL, NULL, NULL) < 0) {
            perror("Select error");
            break;
        }

        // if (FD_ISSET(STDIN_FILENO, &current_fds)) {
        //     if (getline(&client->buffer, &client->buffer_size, stdin) == -1)
        //         break; // Handle STDIN reading
        //     // Send command to server
        // }

        if (FD_ISSET(client->sockfd, &current_fds)) {
            command_handler(client);
        }
    }
}
