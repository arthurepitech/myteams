/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** close_server
*/

#include "../server_config.h"

void close_server(server_t *server)
{
    close(server->sockfd);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->client_sockets[i] > 0)
            close(server->client_sockets[i]);
    }
    free(server);
}
