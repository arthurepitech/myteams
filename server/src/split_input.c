/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** split_input
*/

#include "../include/server_config.h"

void free_result_array(char **result)
{
    for (int i = 0; i < 3; i++) {
        if (result[i] != NULL) {
            free(result[i]);
        }
    }
    free(result);
}

char *copy_token(const char *token)
{
    char *result = malloc(strlen(token) + 1);

    if (result == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }
    strcpy(result, token);
    result[strlen(token)] = '\0';
    return result;
}

bool process_tokens(char **result, char *input)
{
    int index = 0;
    char *token = strtok(input, " ");

    result[index] = copy_token(token);
    if (result[index] == NULL)
        return false;
    index++;
    while ((token = strtok(NULL, "\"")) != NULL && index < 3) {
        if (token[0] == ' ')
            continue;
        result[index] = copy_token(token);
        if (result[index] == NULL)
            return false;
        index++;
    }
    return true;
}

char **allocate_result_array(void)
{
    char **result = malloc(sizeof(char *) * 3);

    if (result == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }
    for (int i = 0; i < 3; i++) {
        result[i] = NULL;
    }
    return result;
}

char **split_input(char *input)
{
    char **result = allocate_result_array();

    if (result == NULL)
        return NULL;
    if (!process_tokens(result, input)) {
        free_result_array(result);
        return NULL;
    }
    return result;
}
