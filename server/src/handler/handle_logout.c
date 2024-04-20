/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_logout
*/

#include "../../include/server_config.h"

int handle_logout(server_t *server, user_t *user, char **args)
{
    server_event_user_logged_out(user->uuid);
    dprintf(user->socket, "%s:%s:", user->uuid, user->name);
    remove_user_from_list(server, user);
    // close_user(user);
    return 0;
}
