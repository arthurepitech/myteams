/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** initialize_client
*/

#include "../include/client_info.h"

client_t *initialize_client(char *ip, int port)
{
    client_t *client = malloc(sizeof(client_t));

    client->sockfd = setup_connection();
    client->is_logged = true;
    if (client->sockfd < 0)
        return NULL;
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_port = htons(port);
    client->server_addr.sin_addr.s_addr = inet_addr(ip);
    if (connect(client->sockfd, (struct sockaddr *)&client->server_addr
        , sizeof(client->server_addr)) < 0) {
        perror("Connection failed");
        return NULL;
    }
    client->buffer = malloc(client->buffer_size);
    if (!client->buffer) {
        perror("Failed to allocate buffer");
        return NULL;
    }
    FD_ZERO(&client->read_fds);
    return client;
}
