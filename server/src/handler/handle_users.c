/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_users
*/

#include "../../include/server_config.h"

int handle_users(server_t *server, user_t *user, char **args)
{
    user_t *current = server->users;

    while (current != NULL) {
        if (current->is_logged_in == 1)
            dprintf(user->socket, "%s:%s:1\n", current->uuid, current->name);
        else
            dprintf(user->socket, "%s:%s:0\n", current->uuid, current->name);
        current = current->next;
    }
    return 0;
}
