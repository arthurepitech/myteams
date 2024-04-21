/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_users
*/

#include "../../include/server_config.h"

#include "../../include/server_config.h"

int handle_users(server_t *server, user_t *user, char **args)
{
    user_t *current = server->users;
    char buffer[1024];
    char userInfo[256];

    (void)args;
    buffer[0] = '\0';
    while (current != NULL) {
        if (current->is_logged_in == 1) {
            snprintf(userInfo, sizeof(userInfo), "%s;%s;1\n"
                , current->uuid, current->name);
        } else {
            snprintf(userInfo, sizeof(userInfo), "%s;%s;0\n"
                , current->uuid, current->name);
        }
        strncat(buffer, userInfo, sizeof(buffer) - strlen(buffer) - 1);
        current = current->next;
    }
    send_formatted_output(user->socket, buffer);
    return 0;
}
