/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_user
*/

#include "../../include/server_config.h"

int handle_user(server_t *server, user_t *user, char **args)
{
    user_t *user_to_send = find_user_by_uuid(server, args[1]);

    if (user_to_send) {
        dprintf(user->socket, "%s:%s:%d\n", user_to_send->uuid
            , user_to_send->name, user_to_send->is_logged_in);
    } else {
        dprintf(user->socket, "error_unknown_user\n");
        return -1;
    }
}
