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

    server_event_user_logged_out(user->uuid);
    snprintf(message, sizeof(message), "%s;%s\n", user->uuid, user->name);
    send_formatted_output(user->socket, message);
    user->is_connected = false;
    return 0;
}
