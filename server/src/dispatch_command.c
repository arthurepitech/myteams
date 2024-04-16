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

static char *extract_remaining_text(const char *input)
{
    if (!input)
        return NULL;
    while (isspace(*input))
        input++;
    if (*input)
        return strdup(input);
    return NULL;
}

static char *extract_next_word(const char **input)
{
    const char *start;

    if (!input || !*input)
        return NULL;
    while (isspace(**input))
        (*input)++;
    start = *input;
    while (**input && !isspace(**input))
        (*input)++;
    if (start != *input)
        return strndup(start, *input - start);
    return NULL;
}

static char **parse_command(const char *input)
{
    char **args = calloc(3, sizeof(char *));
    const char *p = input;
    char *word = NULL;

    if (!input || !args)
        return NULL;
    for (int i = 0; i < 2; i++) {
        word = extract_next_word(&p);
        if (word)
            args[i] = word;
        else
            break;
    }
    if (args[1])
        args[2] = extract_remaining_text(p);
    return args;
}

int dispatch_command(server_t *server, user_t *user, const char *input)
{
    char **args = parse_command(input);
    int result;

    if (!args || !args[0]) {
        free_args(args);
        return -1;
    }
    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strcmp(args[0], command_table[i].command) == 0) {
            result = command_table[i].handler(server, user, args);
            free_args(args);
            return result;
        }
    }
    free_args(args);
    return -1;
}
