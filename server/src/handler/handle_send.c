/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_send
*/

#include "../../include/server_config.h"

int handle_send(server_t *server, user_t *user, char **args)
{
    user_t *user_to_send = find_user_by_uuid(server, args[1]);
    char *message = args[2];

    if (user_to_send && message) {
        send_private_message(user, user_to_send, message);
    } else {
        dprintf(user->socket, "error_unknown_user\n");
        return -1;
    }
    return 0;
}
