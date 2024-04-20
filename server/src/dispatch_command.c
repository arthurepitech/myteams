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
    for (int i = 0; args[i] != NULL; i++)
        free(args[i]);
    free(args);
}

void command_done(server_t *server, user_t *user, char **args)
{
    user_t *current_user = server->users;

    while (current_user != NULL) {
        if (current_user->socket == user->socket) {
            current_user->context_level = user->context_level;
            return;
        }
        current_user = current_user->next;
    }
    dprintf(user->socket, "\n");
    free_args(args);
}

int compare_command(char **args, char *input, char *command)
{
    if (args[0] == NULL)
        return -1;
    if (args[1] == NULL) {
        if (strncmp(args[0], command, strlen(command)) == 0)
            return 0;
        return -1;
    }
    if (strcmp(args[0], command) == 0)
        return 0;
    return -1;
}

int dispatch_command(server_t *server, user_t *user, char *input)
{
    char *to_parse = strtok(input, "\n");
    char **args = split_input(to_parse);
    int result = 0;

    for (int i = 0; command_table[i].command != NULL; i++) {
        if (compare_command(args, input, command_table[i].command) == 0
            && user->is_logged_in == false && i > 2) {
            write(user->socket, "error_unauthorized\n", 19);
            command_done(server, user, args);
            return result;
        }
        if (compare_command(args, input, command_table[i].command) == 0) {
            result = command_table[i].handler(server, user, args);
            command_done(server, user, args);
            return result;
        }
    }
    free_args(args);
    return -1;
}
