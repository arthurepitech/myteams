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
    if (args[1] == NULL) {
        dprintf(user->socket, "Usage: /login [username]\n");
        return 0;
    }
    if (user->is_logged_in == true) {
        dprintf(user->socket, "You are already logged in\n");
        return 0;
    }
    user->name = strdup(args[1]);
    user->is_logged_in = true;
    server_event_user_logged_in(user->uuid);
    dprintf(user->socket, "%s:%s\n", user->uuid, user->name);
    return 0;
}
