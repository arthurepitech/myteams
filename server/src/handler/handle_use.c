/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_use
*/

#include "../../include/server_config.h"

int short_short_use(user_t *user, char **args)
{
    thread_t *thread = user->current_team->channels->threads;
    char buffer[1024];

    while (thread != NULL) {
        if (strncmp(thread->uuid, args[1], strlen(thread->uuid)) == 0) {
            user->context_level = THREAD_CONTEXT;
            snprintf(buffer, sizeof(buffer), "THREAD_CONTEXT\n");
            send_formatted_output(user->socket, buffer);
            return 1;
        }
        thread = thread->next;
    }
    user->current_team = NULL;
    user->context_level = NO_CONTEXT;
    snprintf(buffer, sizeof(buffer), "NO_CONTEXT\n");
    send_formatted_output(user->socket, buffer);
    return 0;
}

int short_use(user_t *user, char **args)
{
    channel_t *channel = user->current_team->channels;
    char buffer[1024];

    while (channel != NULL) {
        if (strncmp(channel->uuid, args[1], strlen(channel->uuid)) == 0) {
            user->context_level = CHANNEL_CONTEXT;
            snprintf(buffer, sizeof(buffer), "CHANNEL_CONTEXT\n");
            send_formatted_output(user->socket, buffer);
            return 1;
        }
        channel = channel->next;
    }
    return short_short_use(user, args);
}

int handle_use(server_t *server, user_t *user, char **args)
{
    team_t *team;
    char buffer[1024];

    if (args[1] == NULL)
        return -1;
    team = find_team_by_uuid(server, args[1]);
    if (team) {
        if (is_user_subscribed_to_team(server, user, args[1])) {
            user->context_level = TEAM_CONTEXT;
            user->current_team = team;
            snprintf(buffer, sizeof(buffer), "TEAM_CONTEXT\n");
            send_formatted_output(user->socket, buffer);
            return 1;
        } else {
            user->current_team = NULL;
            return -1;
        }
    }
    return short_use(user, args);
}
