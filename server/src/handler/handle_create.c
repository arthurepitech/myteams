/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_create
*/

#include "../../include/server_config.h"

void create_reply(server_t *server, user_t *user, char **args)
{
    message_t *new_reply = malloc(sizeof(message_t));
    message_t *current_reply = user->current_team->channels->threads->replies;

    new_reply->uuid = generate_uuid_string();
    new_reply->user_uuid = user->uuid;
    new_reply->body = strdup(args[1]);
    // rajouter args[2] si non null
    new_reply->next = NULL;
    if (current_reply == NULL) {
        user->current_team->channels->threads->replies = new_reply;
    } else {
        while (current_reply->next != NULL)
            current_reply = current_reply->next;
        current_reply->next = new_reply;
    }
    update_use_team(server, user);
    server_event_reply_created(user->current_team->channels->threads->uuid
        , user->uuid, new_reply->body);
    dprintf(user->socket, "%s:%s:%s", user->current_team->channels->threads->uuid
        , user->uuid, new_reply->body);
}

void create_thread(server_t *server, user_t *user, char **args)
{
    thread_t *new_thread = malloc(sizeof(thread_t));
    thread_t *current_thread = user->current_team->channels->threads;

    new_thread->uuid = generate_uuid_string();
    new_thread->title = strdup(args[1]);
    new_thread->body = strdup(args[2]);
    new_thread->replies = NULL;
    new_thread->next = NULL;
    if (current_thread == NULL) {
        user->current_team->channels->threads = new_thread;
    } else {
        while (current_thread->next != NULL)
            current_thread = current_thread->next;
        current_thread->next = new_thread;
    }
    update_use_team(server, user);
    server_event_thread_created(user->current_team->channels->uuid,
        new_thread->uuid, user->uuid, new_thread->title, new_thread->body);
    dprintf(user->socket, "%s:%s:%s:%s:%s", user->current_team->channels->uuid,
        new_thread->uuid, user->uuid, new_thread->title, new_thread->body);
}

void create_channel(server_t *server, user_t *user, char **args)
{
    channel_t *new_channel = malloc(sizeof(channel_t));
    channel_t *current_channel = user->current_team->channels;


    new_channel->uuid = generate_uuid_string();
    new_channel->name = strdup(args[1]);
    new_channel->description = strdup(args[2]);
    new_channel->threads = NULL;
    new_channel->next = NULL;
    if (current_channel == NULL) {
        user->current_team->channels = new_channel;
    } else {
        while (current_channel->next != NULL)
            current_channel = current_channel->next;
        current_channel->next = new_channel;
    }
    update_use_team(server, user);
    server_event_channel_created(user->current_team->uuid, new_channel->uuid,
        new_channel->name);
    dprintf(user->socket, "%s:%s:%s", new_channel->uuid, new_channel->name,
        new_channel->description);
}

void create_team(server_t *server, user_t *user, char **args)
{
    team_t *new_team = malloc(sizeof(team_t));
    team_t *current_team = server->teams;
    int tmp = 0;

    new_team->uuid = generate_uuid_string();
    new_team->name = strdup(args[1]);
    new_team->description = strdup(args[2]);
    new_team->members = NULL;
    new_team->channels = NULL;
    new_team->next = NULL;
    user->current_team = new_team;
    if (current_team == NULL) {
        server->teams = new_team;
    } else {
        while (current_team->next != NULL)
            current_team = current_team->next;
        current_team->next = new_team;
    }
    server_event_team_created(new_team->uuid, args[1], user->uuid);
    dprintf(user->socket, "%s:%s:%s", new_team->uuid, new_team->name,
        new_team->description);
}

int handle_create(server_t *server, user_t *user, char **args)
{
    if (args[1] == NULL || args[2] == NULL)
        return 0;
    if (user->context_level == NO_CONTEXT) {
        create_team(server, user, args);
        return 0;
    }
    if (user->context_level == TEAM_CONTEXT) {
        create_channel(server, user, args);
        return 1;
    }
    if (user->context_level == CHANNEL_CONTEXT) {
        create_thread(server, user, args);
        return 1;
    }
    if (user->context_level == THREAD_CONTEXT) {
        create_reply(server, user, args);
        return 1;
    }
    return 0;
}
