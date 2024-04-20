/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/server_config.h"

int handle_login(server_t *server, user_t *user, char **args)
{
    (void)server;
    char message[1024];

    if (args[1] == NULL) {
        snprintf(message, sizeof(message), "Usage: /login [username]\n");
        send(user->socket, message, strlen(message), 0);
        return 0;
    }
    if (user->is_logged_in == true) {
        snprintf(message, sizeof(message), "You are already logged in\n");
        send(user->socket, message, strlen(message), 0);
        return 0;
    }
    user->name = strdup(args[1]);
    user->is_logged_in = true;
    server_event_user_logged_in(user->uuid);
    snprintf(message, sizeof(message), "%s;%s\n", user->uuid, user->name);
    send_formatted_output(user->socket, message);
    return 0;
}
