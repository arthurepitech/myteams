/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** my_server_loop
*/

#include "../include/server_config.h"

void close_logout_users(server_t *server)
{
    user_t *current_user = server->users;
    user_t *next_user;

    while (current_user != NULL) {
        next_user = current_user->next;
        if (current_user->is_connected == false) {
            close(current_user->socket);
        }
        current_user = next_user;
    }
}

static void check_adding_client(user_t *user, fd_set *readfds, int *max_fd)
{
    if (user->socket > 0) {
        FD_SET(user->socket, readfds);
        if (user->socket > *max_fd)
            *max_fd = user->socket;
    }
}

static void start_loop_values(server_t *server)
{
    user_t *current_user;

    FD_ZERO(&server->readfds);
    FD_SET(server->sockfd, &server->readfds);
    server->max_fd = server->sockfd;
    current_user = server->users;
    while (current_user != NULL) {
        check_adding_client(current_user, &server->readfds, &server->max_fd);
        current_user = current_user->next;
    }
}

int my_server_loop(server_t *server)
{
    user_t *current_user;

    start_loop_values(server);
    if (select(server->max_fd + 1, &server->readfds, NULL, NULL, NULL) < 0) {
        perror("select error");
        exit(EXIT_FAILURE);
    }
    if (FD_ISSET(server->sockfd, &server->readfds))
        accept_new_client(server);
    current_user = server->users;
    while (current_user != NULL) {
        if (current_user->socket > 0
            && FD_ISSET(current_user->socket, &server->readfds))
            handle_client_activity(server, current_user);
        current_user = current_user->next;
    }

    return 0;
}