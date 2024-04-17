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

    if (user->is_logged_in == false) {
        dprintf(user->socket, "You must be logged in to use this command.\n");
        return 0;
    }
    dprintf(user->socket, "Users:\n");
    while (current != NULL) {
        dprintf(user->socket, "\tuuid: %s, name: %s, status: %d\n"
            , current->uuid, current->name, current->is_logged_in);
        client_print_users(current->uuid, current->name
            , current->is_logged_in);
        current = current->next;
    }
    return 0;
}
