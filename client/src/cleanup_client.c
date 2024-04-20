/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** cleanup_client
*/

#include "../include/client_info.h"

void cleanup_client(client_t *client)
{
    if (client->buffer)
        free(client->buffer);
    if (client->sockfd > 0)
        close(client->sockfd);
    free(client);
}
