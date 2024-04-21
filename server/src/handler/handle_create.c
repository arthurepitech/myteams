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
    char output[256];

    new_reply->uuid = generate_uuid_string();
    new_reply->user_uuid = user->uuid;
    new_reply->body = strdup(args[1]);
    new_reply->timestamp = time(NULL);
    new_reply->next = NULL;
    CUR_TH->replies = new_reply;
    update_use_team(server, user);
    server_event_reply_created(CUR_TH->uuid, user->uuid, new_reply->body);
    sprintf(output, "%s;%s;%s;%s\n", CUR_TE->uuid, CUR_TH->uuid
        , user->uuid, new_reply->body);
    send_formatted_output(user->socket, output);
}

void create_thread(server_t *server, user_t *user, char **args)
{
    thread_t *new_thread = malloc(sizeof(thread_t));
    char output[512];

    if (check_existing_thread(CUR_CH, args[1]) == 1) {
        send_formatted_output(user->socket, "error_already_exist\n");
        return;
    }
    new_thread->uuid = generate_uuid_string();
    new_thread->title = strdup(args[1]);
    new_thread->body = strdup(args[2]);
    new_thread->replies = NULL;
    new_thread->timestamp = time(NULL);
    new_thread->next = NULL;
    CUR_TE->channels->threads = new_thread;
    update_use_team(server, user);
    server_event_thread_created(CUR_CH->uuid, new_thread->uuid
        , user->uuid, new_thread->title, new_thread->body);
    sprintf(output, "%s;%s;%s;%s;%s\n", new_thread->uuid, user->uuid
        , convert_time_to_string(new_thread->timestamp)
        , new_thread->title, new_thread->body);
    send_formatted_output(user->socket, output);
}

void create_channel(server_t *server, user_t *user, char **args)
{
    channel_t *new_channel = malloc(sizeof(channel_t));
    char output[256];

    if (check_existing_channel(CUR_TE, args[1]) == 1) {
        send_formatted_output(user->socket, "error_already_exist\n");
        return;
    }
    new_channel->uuid = generate_uuid_string();
    new_channel->name = strdup(args[1]);
    new_channel->description = strdup(args[2]);
    new_channel->threads = NULL;
    new_channel->next = NULL;
    CUR_TE->channels = new_channel;
    update_use_team(server, user);
    server_event_channel_created(CUR_TE->uuid
        , new_channel->uuid, new_channel->name);
    sprintf(output, "%s;%s;%s\n", new_channel->uuid
        , new_channel->name, new_channel->description);
    send_formatted_output(user->socket, output);
}

void create_team(server_t *server, user_t *user, char **args)
{
    team_t *new_team = malloc(sizeof(team_t));
    char output[256];

    if (check_existing_team(server, args[1]) == 1) {
        send_formatted_output(user->socket, "error_already_exist\n");
        return;
    }
    new_team->uuid = generate_uuid_string();
    new_team->name = strdup(args[1]);
    new_team->description = strdup(args[2]);
    new_team->members = NULL;
    new_team->channels = NULL;
    new_team->next = server->teams;
    server->teams = new_team;
    server_event_team_created(new_team->uuid, args[1], user->uuid);
    sprintf(output, "%s;%s;%s\n", new_team->uuid
        , new_team->name, new_team->description);
    send_formatted_output(user->socket, output);
}

int handle_create(server_t *server, user_t *user, char **args)
{
    (void)server;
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
