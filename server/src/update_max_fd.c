/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** update_max_fd
*/

#include "../include/server_config.h"

void update_max_fd(server_t *server)
{
    int sd = 0;

    server->max_fd = server->sockfd;
    for (int i = 0; i < MAX_CLIENTS; i++) {
        sd = server->users[i].socket;
        if (sd > 0 && sd > server->max_fd)
            server->max_fd = sd;
    }
}
