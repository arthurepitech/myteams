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
        printf("current_channel->uuid: %s\n", current_channel->uuid);
        printf("channel_uuid: %s\n", channel_uuid);
        if (strcmp(current_channel->uuid, channel_uuid) == 0)
            return current_channel;
        current_channel = current_channel->next;
    }
    return NULL;
}

channel_t *find_channel_by_uuid(server_t *server, const char *channel_uuid)
{
    team_t *current_team = server->teams;
    channel_t *channel = NULL;

    while (current_team != NULL) {
        channel = navigate_through_channels(current_team, channel_uuid);
        if (channel)
            return channel;
        current_team = current_team->next;
    }
    return NULL;
}

channel_t *find_channel_in_team_by_uuid(team_t *team, const char *channel_uuid)
{
    channel_t *current_channel = team->channels;

    printf("Scearching for channel with uuid: %s\n", channel_uuid);
    while (current_channel != NULL) {
        printf("current_channel->uuid: %s\n", current_channel->uuid);
        if (strcmp(current_channel->uuid, channel_uuid) == 0) {
            printf("Found channel with uuid: %s\n", channel_uuid);
            return current_channel;
        }
        current_channel = current_channel->next;
    }
    return NULL;
}
