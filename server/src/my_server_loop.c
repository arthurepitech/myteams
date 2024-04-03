/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** my_server_loop
*/

#include "../include/server_config.h"

void check_adding_client(server_t *server, int i)
{
    if (SU_SOCKET(i) > 0) {
        FD_SET(SU_SOCKET(i), &server->readfds);
        if (SU_SOCKET(i) > server->max_fd)
            server->max_fd = SU_SOCKET(i);
    }
}

void start_loop_values(server_t *server)
{
    FD_ZERO(&server->readfds);
    FD_SET(server->sockfd, &server->readfds);
    server->max_fd = server->sockfd;
    for (int i = 0; i < MAX_CLIENTS; i++)
        check_adding_client(server, i);
}

int my_server_loop(server_t *server)
{
    start_loop_values(server);
    if (select(server->max_fd + 1, &server->readfds, NULL, NULL, NULL) < 0) {
        perror("select error");
        exit(EXIT_FAILURE);
    }
    if (FD_ISSET(server->sockfd, &server->readfds)) {
        accept_new_client(server);
    }
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (SU_SOCKET(i) > 0
            && FD_ISSET(SU_SOCKET(i), &server->readfds)) {
            handle_client_activity(server, i);
        }
        if (server->users[i].client_socket > 0
            && FD_ISSET(server->users[i].client_socket, &server->readfds)) {
            handle_client_activity(server, i);
        }
    }
    return 0;
}
