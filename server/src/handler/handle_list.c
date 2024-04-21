/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_list
*/

#include "../../include/server_config.h"

void list_replies(user_t *user)
{
    thread_t *current = user->current_team->channels->threads;
    char output[1024] = {0};
    char reply_info[256];

    output[0] = '\0';
    while (current) {
        reply_info[0] = '\0';
        sprintf(reply_info, "%s;%s;%s;%s\n",
                current->uuid,
                current->user_uuid,
                convert_time_to_string(current->timestamp),
                current->body);
        strcat(output, reply_info);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

void list_threads(user_t *user)
{
    thread_t *current = user->current_team->channels->threads;
    char output[1024] = {0};
    char thread_info[256];

    output[0] = '\0';
    while (current) {
        thread_info[0] = '\0';
        sprintf(thread_info, "%s;%s;%s;%s;%s\n",
                current->uuid,
                current->user_uuid,
                convert_time_to_string(current->timestamp),
                current->title,
                current->body);
        strcat(output, thread_info);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

void list_channels(user_t *user)
{
    channel_t *current = user->current_team->channels;
    char output[1024] = {0};
    char channel_info[256];

    output[0] = '\0';
    while (current) {
        channel_info[0] = '\0';
        sprintf(channel_info, "%s;%s;%s\n",
                current->uuid,
                current->name,
                current->description);
        strcat(output, channel_info);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

void list_teams(server_t *server, user_t *user)
{
    team_t *current = server->teams;
    char output[1024] = {0};
    char team_info[256];

    output[0] = '\0';
    while (current) {
        team_info[0] = '\0';
        sprintf(team_info, "%s;%s;%s\n",
                current->name,
                current->description,
                current->uuid);
        strcat(output, team_info);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

int handle_list(server_t *server, user_t *user, char **args)
{
    (void)args;
    if (user->context_level == NO_CONTEXT) {
        list_teams(server, user);
        return 1;
    }
    if (user->context_level == TEAM_CONTEXT) {
        list_channels(user);
        return 1;
    }
    if (user->context_level == CHANNEL_CONTEXT) {
        list_threads(user);
        return 1;
    }
    if (user->context_level == THREAD_CONTEXT) {
        list_replies(user);
        return 1;
    }
    return -1;
}
