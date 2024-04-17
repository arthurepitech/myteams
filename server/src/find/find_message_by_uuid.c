/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** find_message_by_uuid
*/

#include "../../include/server_config.h"

message_t *get_message_by_uuid(thread_t *thread, const char *message_uuid)
{
    message_t *current_message = thread->replies;

    while (current_message != NULL) {
        if (strcmp(current_message->uuid, message_uuid) == 0)
            return current_message;
        current_message = current_message->next;
    }
    return NULL;
}

message_t *short_message_thread(thread_t *current_thread
    , const char *message_uuid)
{
    message_t *message;

    while (current_thread != NULL) {
        message = get_message_by_uuid(current_thread, message_uuid);
        if (message)
            return message;
        current_thread = current_thread->next;
    }
    return NULL;
}

message_t *short_message_channel(channel_t *current_channel
    , const char *message_uuid)
{
    thread_t *current_thread = current_channel->threads;
    message_t *message;

    while (current_thread != NULL) {
        message = short_message_thread(current_thread, message_uuid);
        if (message)
            return message;
        current_thread = current_thread->next;
    }
    return NULL;
}

message_t *find_message_by_uuid(server_t *server, const char *message_uuid)
{
    team_t *current_team = server->teams;
    channel_t *current_channel;
    message_t *message;

    while (current_team != NULL) {
        current_channel = current_team->channels;
        message = short_message_channel(current_channel, message_uuid);
        if (message)
            return message;
        current_team = current_team->next;
    }
    return NULL;
}
