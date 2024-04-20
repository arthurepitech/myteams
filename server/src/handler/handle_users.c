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
        dprintf(user->socket, "%s:%s:%d\n", current->uuid, current->name
            , current->is_logged_in);
        client_print_users(current->uuid, current->name
            , current->is_logged_in);
        current = current->next;
    }
    return 0;
}
