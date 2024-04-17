/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** dispatch_command
*/

#include "../include/server_config.h"
#include <ctype.h>

command_entry_t command_table[] = {
    {"/help", handle_help},
    {"/login", handle_login},
    {"/logout", handle_logout},
    {"/users", handle_users},
    {"/user", handle_user},
    {"/send", handle_send},
    {"/messages", handle_messages},
    {"/subscribe", handle_subscribe},
    {"/subscribed", handle_subscribed},
    {"/unsubscribe", handle_unsubscribe},
    {"/use", handle_use},
    {"/create", handle_create},
    {"/list", handle_list},
    {"/info", handle_info},
    {NULL, NULL}
};

void free_args(char **args)
{
    if (!args)
        return;
    if (args[2] != NULL)
        free(args[2]);
}

int dispatch_command(server_t *server, user_t *user, char *input)
{
    char **args = split_input(input);
    int result = 0;

    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strncmp(args[0], command_table[i].command
            , strlen(args[0]) - 1) == 0) {
            result = command_table[i].handler(server, user, args);
            free_args(args);
            return result;
        }
    }
    free_args(args);
    return -1;
}
