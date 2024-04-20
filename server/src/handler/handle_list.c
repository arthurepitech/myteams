/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_list
*/

#include "../../include/server_config.h"

void list_replies(server_t *server, user_t *user)
{
    thread_t *current = user->current_team->channels->threads;
    char *output = calloc(1000, sizeof(char));

    while (current != NULL) {
        strcat(output, current->uuid);
        strcat(output, ":");
        strcat(output, current->user_uuid);
        strcat(output, ":");
        strcat(output, current->timestamp);
        strcat(output, ":");
        strcat(output, current->body);
        if (current->next != NULL)
            strcat(output, "\n");
        current = current->next;
    }
    dprintf(user->socket, "%s\n", output);
    free(output);
}

void list_threads(server_t *server, user_t *user)
{
    thread_t *current = user->current_team->channels->threads;
    char *output = calloc(1000, sizeof(char));

    while (current != NULL) {
        strcat(output, current->uuid);
        strcat(output, ":");
        strcat(output, current->user_uuid);
        strcat(output, ":");
        strcat(output, current->timestamp);
        strcat(output, ":");
        strcat(output, current->body);
        if (current->next != NULL)
            strcat(output, "\n");
        current = current->next;
    }
    dprintf(user->socket, "%s\n", output);
    free(output);
}

void list_channels(server_t *server, user_t *user)
{
    channel_t *current = user->current_team->channels;
    char *output = calloc(1000, sizeof(char));

    while (current != NULL) {
        strcat(output, current->uuid);
        strcat(output, ":");
        strcat(output, current->name);
        strcat(output, ":");
        strcat(output, current->description);
        if (current->next != NULL)
            strcat(output, "\n");
        current = current->next;
    }
    dprintf(user->socket, "%s\n", output);
    free(output);
}

void list_teams(server_t *server, user_t *user)
{
    team_t *current = server->teams;
    char *output = calloc(1000, sizeof(char));

    while (current != NULL) {
        strcat(output, current->name);
        strcat(output, ":");
        strcat(output, current->description);
        strcat(output, ":");
        strcat(output, current->uuid);
        if (current->next != NULL)
            strcat(output, "\n");
        current = current->next;
    }
    dprintf(user->socket, "%s\n", output);
    free(output);
}

int handle_list(server_t *server, user_t *user, char **args)
{
    if (user->context_level == NO_CONTEXT) {
        list_teams(server, user);
        return 1;
    }
    if (user->context_level == TEAM_CONTEXT) {
        list_channels(server, user);
        return 1;
    }
    if (user->context_level == CHANNEL_CONTEXT) {
        list_threads(server, user);
        return 1;
    }
    if (user->context_level == THREAD_CONTEXT) {
        list_replies(server, user);
        return 1;
    }
    return -1;
}
