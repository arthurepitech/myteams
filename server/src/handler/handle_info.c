/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_info
*/

#include "../../include/server_config.h"

void info_thread(server_t *server, user_t *user)
{
    thread_t *thread =find_thread_by_uuid(server
        , user->current_team->channels->threads->uuid);

    dprintf(user->socket, "%s:%s:%s:%s:%s\n", thread->uuid, thread->user_uuid
        , thread->timestamp, thread->title, thread->body);
}

void info_channel(server_t *server, user_t *user)
{
    channel_t *channel = find_channel_by_uuid
        (server, user->current_team->channels->uuid);

    dprintf(user->socket, "%s:%s:%s\n", channel->uuid, channel->name
        , channel->description);
}

void info_team(server_t *server, user_t *user)
{
    team_t *team = find_team_by_uuid(server, user->current_team->uuid);

    dprintf(user->socket, "%s:%s:%s\n", team->uuid, team->name
        , team->description);
}

void list_connected_users(server_t *server, user_t *user)
{
    user_t *current = server->users;

    while (current != NULL) {
        if (current->is_logged_in == 1)
            dprintf(user->socket, "%s:%s:1\n", current->uuid, current->name);
        else
            dprintf(user->socket, "%s:%s:0\n", current->uuid, current->name);
        current = current->next;
    }
}

int handle_info(server_t *server, user_t *user, char **args)
{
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
