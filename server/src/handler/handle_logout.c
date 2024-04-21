/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_logout
*/

#include "../../include/server_config.h"

int handle_logout(server_t *server, user_t *user, char **args)
{
    char message[256];

    (void)args;
    (void)server;
    server_event_user_logged_out(user->uuid);
    snprintf(message, sizeof(message), "%s;%s\n", user->uuid, user->name);
    send_formatted_output(user->socket, message);
    if (server->max_fd == user->socket)
        server->max_fd--;
    user->is_connected = false;
    user->is_logged_in = false;
    close(user->socket);
    user->socket = -1;
    return 0;
}
