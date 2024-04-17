/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** accept_new_connection
*/

#include "../include/server_config.h"

static user_t *create_new_user(int new_socket)
{
    user_t *new_user = malloc(sizeof(user_t));

    if (!new_user) {
        perror("malloc failed for new user");
        close(new_socket);
        return NULL;
    }
    new_user->socket = new_socket;
    new_user->uuid = generate_uuid_string();
    new_user->name = NULL;
    new_user->is_logged_in = false;
    new_user->is_connected = true;
    new_user->next = NULL;
    new_user->private_message = NULL;
    new_user->context_level = NO_CONTEXT;
    new_user->current_channel = NULL;
    new_user->current_thread = NULL;
    new_user->current_team = NULL;
    new_user->subscribed_teams = NULL;
    return new_user;
}

void accept_new_client(server_t *server)
{
    int addrlen = sizeof(server->serv_addr);
    int new_socket = accept(server->sockfd,
        (struct sockaddr *)&server->serv_addr, (socklen_t *)&addrlen);
    user_t *new_user;
    user_t *current;

    if (new_socket < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    new_user = create_new_user(new_socket);
    if (server->users == NULL) {
        server->users = new_user;
    } else {
        current = server->users;
        while (current->next != NULL)
            current = current->next;
        current->next = new_user;
    }
}
