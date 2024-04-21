/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** check_existing_component
*/

#include "../include/server_config.h"

int check_existing_team(server_t *server, const char *team_name)
{
    team_t *current_team = server->teams;

    while (current_team != NULL) {
        if (strcmp(current_team->name, team_name) == 0)
            return 1;
        current_team = current_team->next;
    }
    return 0;
}

int check_existing_channel(team_t *team, const char *channel_name)
{
    channel_t *current_channel = team->channels;

    while (current_channel != NULL) {
        if (strcmp(current_channel->name, channel_name) == 0)
            return 1;
        current_channel = current_channel->next;
    }
    return 0;
}

int check_existing_thread(channel_t *channel, const char *thread_title)
{
    thread_t *current_thread = channel->threads;

    while (current_thread != NULL) {
        if (strcmp(current_thread->title, thread_title) == 0)
            return 1;
        current_thread = current_thread->next;
    }
    return 0;
}
