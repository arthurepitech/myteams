/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_help
*/

#include "../../include/server_config.h"

int handle_help(server_t *server, user_t *user, char **args)
{
    (void)server;
    (void)args;
    send_formatted_output(user->socket, "help\n");
    return 0;
}
