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
    char buffer[1024];

    if (!user_to_send || !message) {
        snprintf(buffer, sizeof(buffer), "error_unknown_user;%s\n", args[1]);
        send_formatted_output(user->socket, buffer);
        return -1;
    }
    send_private_message(user, user_to_send, message);
    return 0;
}
