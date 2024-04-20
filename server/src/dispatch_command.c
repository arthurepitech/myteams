/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** dispatch_command
*/

#include "../include/server_config.h"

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
    for (int i = 0; args[i] != NULL; i++)
        free(args[i]);
    free(args);
}

int handle_authorization_and_execute(server_t *server
    , user_t *user, char **args, int cmd_index)
{
    if (!user->is_logged_in && cmd_index > 1) {
        send_formatted_output(user->socket, "error_unauthorized\n");
        return -1;
    }
    return command_table[cmd_index].handler(server, user, args);
}

int process_command(server_t *server, user_t *user, char **args)
{
    int result = -1;

    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strncmp(args[0], command_table[i].command,
            strlen( command_table[i].command)) == 0) {
            result = handle_authorization_and_execute(server, user, args, i);
            break;
        }
    }
    return result;
}

int dispatch_command(server_t *server, user_t *user, char *input)
{
    char *to_parse;
    char **args;
    int result = -1;

    to_parse = strtok(input, "\n");
    args = split_input(to_parse);
    if (args && args[0])
        result = process_command(server, user, args);
    free_args(args);
    return result;
}
