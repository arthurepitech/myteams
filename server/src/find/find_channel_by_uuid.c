/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** find_channel_by_uuid
*/

#include "../../include/server_config.h"

channel_t *get_channel_by_uuid(team_t *team, const char *channel_uuid)
{
    channel_t *current_channel = team->channels;

    while (current_channel != NULL) {
        if (strcmp(current_channel->uuid, channel_uuid) == 0)
            return current_channel;
        current_channel = current_channel->next;
    }
    return NULL;
}

channel_t *navigate_through_channels(team_t *team, const char *channel_uuid)
{
    channel_t *current_channel = team->channels;

    while (current_channel != NULL) {
        if (strcmp(current_channel->uuid, channel_uuid) == 0)
            return current_channel;
        current_channel = current_channel->next;
    }
    return NULL;
}

channel_t *find_channel_by_uuid(server_t *server, const char *channel_uuid)
{
    team_t *current_team = server->teams;
    channel_t *channel;

    while (current_team != NULL) {
        channel = navigate_through_channels(current_team, channel_uuid);
        if (channel)
            return channel;
        current_team = current_team->next;
    }
    return NULL;
}
