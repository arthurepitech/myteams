/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** find_thread_by_uuid
*/

#include "../../include/server_config.h"

thread_t *get_thread_by_uuid(channel_t *channel, const char *thread_uuid)
{
    thread_t *current_thread = channel->threads;

    while (current_thread != NULL) {
        if (strcmp(current_thread->uuid, thread_uuid) == 0)
            return current_thread;
        current_thread = current_thread->next;
    }
    return NULL;
}

thread_t *short_thread_function(channel_t *current_channel
    , const char *thread_uuid)
{
    thread_t *thread;

    while (current_channel != NULL) {
        thread = get_thread_by_uuid(current_channel, thread_uuid);
        if (thread)
            return thread;
        current_channel = current_channel->next;
    }
    return NULL;
}

thread_t *find_thread_by_uuid(server_t *server, const char *thread_uuid)
{
    team_t *current_team = server->teams;
    channel_t *current_channel;
    thread_t *thread;

    while (current_team != NULL) {
        current_channel = current_team->channels;
        thread = short_thread_function(current_channel, thread_uuid);
        if (thread)
            return thread;
        current_team = current_team->next;
    }
    return NULL;
}
