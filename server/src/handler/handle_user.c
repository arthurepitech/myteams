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
    char buffer[1024];

    if (user_to_send) {
        if (user_to_send->is_logged_in == true) {
            snprintf(buffer, sizeof(buffer), "%s;%s;1\n"
                , user_to_send->uuid, user_to_send->name);
        } else {
            snprintf(buffer, sizeof(buffer), "%s;%s;0\n"
                , user_to_send->uuid, user_to_send->name);
        }
        send_formatted_output(user->socket, buffer);
    } else {
        snprintf(buffer, sizeof(buffer), "error_unknown_user;%s\n", args[1]);
        send_formatted_output(user->socket, buffer);
        return -1;
    }
    return 0;
}
