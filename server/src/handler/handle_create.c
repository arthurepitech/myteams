/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_create
*/

#include "../../include/server_config.h"

void create_reply(user_t *user, const char *reply_body)
{
    message_t *new_reply = malloc(sizeof(message_t));
    message_t *current_reply = user->current_thread->replies;

    new_reply->uuid = generate_uuid_string();
    new_reply->user_uuid = user->uuid;
    new_reply->body = strdup(reply_body);
    new_reply->next = NULL;
    if (current_reply == NULL) {
        user->current_thread->replies = new_reply;
    } else {
        while (current_reply->next != NULL)
            current_reply = current_reply->next;
        current_reply->next = new_reply;
    }
    server_event_reply_created(user->current_thread->uuid
        , user->uuid, reply_body);
}

void create_thread(user_t *user, const char *thread_title,
    const char *thread_body)
{
    thread_t *new_thread = malloc(sizeof(thread_t));
    thread_t *current_thread = user->current_channel->threads;

    new_thread->uuid = generate_uuid_string();
    new_thread->title = strdup(thread_title);
    new_thread->body = strdup(thread_body);
    new_thread->user_uuid = strdup(user->uuid);
    new_thread->replies = NULL;
    new_thread->next = NULL;
    if (current_thread == NULL) {
        user->current_channel->threads = new_thread;
    } else {
        while (current_thread->next != NULL)
            current_thread = current_thread->next;
        current_thread->next = new_thread;
    }
    server_event_thread_created(user->current_channel->uuid, new_thread->uuid,
        user->uuid, thread_title, thread_body);
}

void create_channel(team_t *team, const char *channel_name,
    const char *channel_description)
{
    channel_t *new_channel = malloc(sizeof(channel_t));
    channel_t *current_channel = team->channels;

    new_channel->uuid = generate_uuid_string();
    new_channel->name = strdup(channel_name);
    new_channel->description = strdup(channel_description);
    new_channel->threads = NULL;
    new_channel->next = NULL;
    if (current_channel == NULL) {
        team->channels = new_channel;
    } else {
        while (current_channel->next != NULL)
            current_channel = current_channel->next;
        current_channel->next = new_channel;
    }
    server_event_channel_created(team->uuid, new_channel->uuid, channel_name);
}

void create_team(server_t *server, user_t *user, char **args)
{
    team_t *new_team = malloc(sizeof(team_t));
    team_t *current_team = server->teams;

    new_team->uuid = generate_uuid_string();
    new_team->name = strdup(args[1]);
    new_team->description = strdup(args[2]);
    new_team->members = NULL;
    new_team->channels = NULL;
    new_team->next = NULL;
    if (current_team == NULL) {
        server->teams = new_team;
    } else {
        while (current_team->next != NULL)
            current_team = current_team->next;
        current_team->next = new_team;
    }
    server_event_team_created(new_team->uuid, args[1], user->uuid);
}

int handle_create(server_t *server, user_t *user, char **args)
{
    if (user->context_level == NO_CONTEXT) {
        create_team(server, user, args);
        return 0;
    }
    if (user->context_level == TEAM_CONTEXT) {
        create_channel(user->current_team, args[1], args[2]);
        return 1;
    }
    if (user->context_level == CHANNEL_CONTEXT) {
        create_thread(user, args[1], args[2]);
        return 1;
    }
    if (user->context_level == THREAD_CONTEXT) {
        create_reply(user, args[1]);
        return 1;
    }
    return 0;
}
