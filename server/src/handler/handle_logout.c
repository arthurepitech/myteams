/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_logout
*/

#include "../../include/server_config.h"

int handle_logout(server_t *server, user_t *user, char **args)
{
    (void)args;
    (void)server;
    char message[256];

    snprintf(message, sizeof(message), "%s;%s\n", user->uuid, user->name);
    send_formatted_output(user->socket, message);
    if (server->max_fd == user->socket)
        server->max_fd--;
    // close(user->socket);
    user->is_connected = false;
            close(user->socket);
        user->socket = -1;
    return 0;
}
