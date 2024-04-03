/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** accept_new_connection
*/

#include "../include/server_config.h"

void accept_new_client(server_t *server)
{
    int addrlen = sizeof(server->serv_addr);
    int new_socket = accept(server->sockfd,
        (struct sockaddr *)&server->serv_addr, (socklen_t *)&addrlen);

    if (new_socket < 0) {
        perror("accept");
        exit(84);
    }
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (server->users[i].client_socket == 0) {
            server->users[i].client_socket = new_socket;
            printf("New connection, socket fd is %d, ip is: %s, port: %d\n",
                new_socket, inet_ntoa(server->serv_addr.sin_addr)
                , ntohs(server->serv_addr.sin_port));
            break;
        }
    }
}
