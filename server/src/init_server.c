/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** init_server
*/

#include "../include/server_config.h"

struct sockaddr_in get_sockaddr_in(int port)
{
    struct sockaddr_in serv_addr;

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(port);
    return serv_addr;
}

int set_socket_options(server_t *server)
{
    if (setsockopt(server->sockfd, SOL_SOCKET, SO_REUSEADDR
        , &(int){1}, sizeof(int)) < 0) {
        perror("Failed to set socket options");
        return 84;
    }
    if (bind(server->sockfd, (struct sockaddr *)&server->serv_addr
        , sizeof(server->serv_addr)) < 0) {
        perror("ERROR on binding");
        return 84;
    }
    return 0;
}

server_t *init_server(int port)
{
    server_t *server = malloc(sizeof(server_t));

    server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
    server->serv_addr = get_sockaddr_in(port);
    server->users = NULL;
    server->teams = NULL;
    if (server->sockfd < 0) {
        perror("ERROR opening socket");
        exit(84);
    }
    if (set_socket_options(server) == 84)
        return NULL;
    listen(server->sockfd, MAX_CLIENTS);
    return server;
}
