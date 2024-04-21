/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/server_config.h"

int handle_login(server_t *server, user_t *user, char **args)
{
    char message[1024];

    (void)server;
    if (args[1] == NULL || user->is_logged_in == true)
        return 0;
    user->name = strdup(args[1]);
    user->is_logged_in = true;
    server_event_user_logged_in(user->uuid);
    snprintf(message, sizeof(message), "%s;%s\n", user->uuid, user->name);
    send_formatted_output(user->socket, message);
    return 0;
}
