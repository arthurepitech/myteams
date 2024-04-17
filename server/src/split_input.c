/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** split_input
*/

#include "../include/server_config.h"

void handle_memory_failure(void)
{
    fprintf(stderr, "Allocation mémoire échouée\n");
    exit(1);
}

char *skip_whitespace(char *str)
{
    while (*str && (*str == ' ' || *str == '\n'))
        str++;
    return str;
}

char *get_next_word(char **input)
{
    char *start = *input;

    while (**input && **input != ' ' && **input != '\n')
        (*input)++;
    if (**input) {
        **input = '\0';
        (*input)++;
    } else if (start == *input) {
        return NULL;
    }
    return start;
}

char **split_input(char *input)
{
    char **args = malloc(3 * sizeof(char *));

    if (!args)
        handle_memory_failure();
    input = skip_whitespace(input);
    args[0] = get_next_word(&input);
    input = skip_whitespace(input);
    args[1] = get_next_word(&input);
    input = skip_whitespace(input);
    if (*input) {
        args[2] = strdup(input);
        if (!args[2])
            handle_memory_failure();
    } else {
        args[2] = NULL;
    }
    return args;
}
