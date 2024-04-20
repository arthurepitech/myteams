/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** initialize_client
*/

#include "../include/client_info.h"

int initialize_client(client_t *client, char *ip, int port)
{
    client->sockfd = setup_connection();
    if (client->sockfd < 0)
        return 1;
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_port = htons(port);
    client->server_addr.sin_addr.s_addr = inet_addr(ip);
    if (connect(client->sockfd, (struct sockaddr *)&client->server_addr
        , sizeof(client->server_addr)) < 0) {
        perror("Connection failed");
        return 1;
    }
    client->buffer = malloc(client->buffer_size);
    if (!client->buffer) {
        perror("Failed to allocate buffer");
        return 1;
    }
    FD_ZERO(&client->read_fds);
    return 0;
}
