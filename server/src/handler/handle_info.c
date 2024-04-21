/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_info
*/

#include "../../include/server_config.h"

void info_thread(server_t *server, user_t *user)
{
    thread_t *thread = find_thread_by_uuid(server
        , user->current_team->channels->threads->uuid);
    char output[1024];

    sprintf(output, "%s;%s;%s;%s;%s\n", thread->uuid
        , thread->user_uuid, convert_time_to_string(thread->timestamp)
        , thread->title, thread->body);
    send_formatted_output(user->socket, output);
}

void info_channel(server_t *server, user_t *user)
{
    channel_t *channel = find_channel_by_uuid(server
        , user->current_team->channels->uuid);
    char output[1024];

    sprintf(output, "%s;%s;%s\n", channel->uuid
        , channel->name, channel->description);
    send_formatted_output(user->socket, output);
}

void info_team(server_t *server, user_t *user)
{
    team_t *team = find_team_by_uuid(server, user->current_team->uuid);
    char output[1024];

    sprintf(output, "%s;%s;%s\n", team->uuid, team->name, team->description);
    send_formatted_output(user->socket, output);
}

void list_connected_users(server_t *server, user_t *user)
{
    user_t *current = server->users;
    char output[2048] = {0};
    char user_info[256];

    while (current) {
        sprintf(user_info, "%s;%s;%d\n", current->uuid
            , current->name, current->is_logged_in);
        strcat(output, user_info);
        user_info[0] = '\0';
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

int handle_info(server_t *server, user_t *user, char **args)
{
    (void)args;
    if (user->context_level == NO_CONTEXT) {
        list_connected_users(server, user);
        return 1;
    }
    if (user->context_level == TEAM_CONTEXT) {
        info_team(server, user);
        info_channel(server, user);
        return 1;
    }
    if (user->context_level == CHANNEL_CONTEXT) {
        info_channel(server, user);
        return 1;
    }
    if (user->context_level == THREAD_CONTEXT) {
        info_thread(server, user);
        return 1;
    }
    return 0;
}
