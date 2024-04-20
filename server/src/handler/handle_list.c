/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_list
*/

#include "../../include/server_config.h"

void list_replies(server_t *server, user_t *user)
{
    message_t *current = user->current_team->channels->threads->replies;

    while (current != NULL) {
        dprintf(user->socket, "Message: %s\n", current->body);
        dprintf(user->socket, "Message uuid: %s\n", current->uuid);
        dprintf(user->socket, "User name: %s\n"
            , find_user_by_uuid(server, current->user_uuid)->name);
        dprintf(user->socket, "User uuid: %s\n", current->user_uuid);
        current = current->next;
    }
}

void list_threads(server_t *server, user_t *user)
{
    thread_t *current = user->current_team->channels->threads;

    while (current != NULL) {
        dprintf(user->socket, "Thread title: %s\n", current->title);
        dprintf(user->socket, "Thread message: %s\n", current->body);
        dprintf(user->socket, "Thread uuid: %s\n", current->uuid);
        current = current->next;
    }
}

void list_channels(server_t *server, user_t *user)
{
    channel_t *current = user->current_team->channels;

    while (current != NULL) {
        dprintf(user->socket, "Channel name: %s\n", current->name);
        dprintf(user->socket, "Channel description: %s\n"
            , current->description);
        dprintf(user->socket, "Channel uuid: %s\n", current->uuid);
        current = current->next;
    }
}

void list_teams(server_t *server, user_t *user)
{
    team_t *current = server->teams;
    char *output = calloc(1000, sizeof(char));
    int tmp = 0;

    while (current != NULL) {
        strcat(output, current->name);
        strcat(output, ":");
        strcat(output, current->description);
        tmp = strlen(output);
        output[tmp] = '\0';
        strcat(output, ":");
        strcat(output, current->uuid);
        if (current->next != NULL)
            strcat(output, "|");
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
