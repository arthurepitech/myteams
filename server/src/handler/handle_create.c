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
    message_t *current_reply = CUR_REP;

    new_reply->uuid = generate_uuid_string();
    new_reply->user_uuid = user->uuid;
    new_reply->body = strdup(args[1]);
    // rajouter args[2] si non null
    new_reply->timestamp = time(NULL);
    new_reply->next = NULL;
    if (current_reply == NULL) {
        CUR_TH->replies = new_reply;
    } else {
        while (current_reply->next != NULL)
            current_reply = current_reply->next;
        current_reply->next = new_reply;
    }
    (server, user);
    server_event_reply_created(CUR_TH->uuid, user->uuid, new_reply->body);
    dprintf(user->socket, "%s:%s:%s:%s\n", CUR_TE->uuid, CUR_TH->uuid,
        user->uuid, new_reply->body);
}

void create_thread(server_t *server, user_t *user, char **args)
{
    thread_t *new_thread = malloc(sizeof(thread_t));
    thread_t *current_thread = CUR_TH;

    new_thread->uuid = generate_uuid_string();
    new_thread->title = strdup(args[1]);
    new_thread->body = strdup(args[2]);
    new_thread->replies = NULL;
    new_thread->timestamp = time(NULL);
    new_thread->next = NULL;
    if (current_thread == NULL) {
        CUR_TH = new_thread;
    } else {
        while (current_thread->next != NULL)
            current_thread = current_thread->next;
        current_thread->next = new_thread;
    }
    update_use_team(server, user);
    server_event_thread_created(CUR_CH->uuid,
        new_thread->uuid, user->uuid, new_thread->title, new_thread->body);
    dprintf(user->socket, "%s:%s:%s:%s:%s\n", new_thread->uuid, user->uuid,
        new_thread->timestamp, new_thread->title, new_thread->body);
}

void create_channel(server_t *server, user_t *user, char **args)
{
    channel_t *new_channel = malloc(sizeof(channel_t));
    channel_t *current_channel = CUR_CH;

    new_channel->uuid = generate_uuid_string();
    new_channel->name = strdup(args[1]);
    new_channel->description = strdup(args[2]);
    new_channel->threads = NULL;
    new_channel->next = NULL;
    if (current_channel == NULL) {
        CUR_CH = new_channel;
    } else {
        while (current_channel->next != NULL)
            current_channel = current_channel->next;
        current_channel->next = new_channel;
    }
    update_use_team(server, user);
    server_event_channel_created(CUR_TE->uuid, new_channel->uuid,
        new_channel->name);
    dprintf(user->socket, "%s:%s:%s\n", new_channel->uuid, new_channel->name,
        new_channel->description);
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
    CUR_TE = new_team;
    if (current_team == NULL) {
        server->teams = new_team;
    } else {
        while (current_team->next != NULL)
            current_team = current_team->next;
        current_team->next = new_team;
    }
    server_event_team_created(new_team->uuid, args[1], user->uuid);
    dprintf(user->socket, "%s:%s:%s\n", new_team->uuid, new_team->name
        , new_team->description);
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
