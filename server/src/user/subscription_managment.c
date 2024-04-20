/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** subscription_managment
*/

#include "../../include/server_config.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_user_subscribed_to_team(server_t *server, user_t *user, const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);

    if (!team)
        return -1;
    while (team->members != NULL) {
        if (strcmp(team->members->uuid, user->uuid) == 0)
            return 1;
        team->members = team->members->next;
    }
    return 0;
}

int subscribe_user_to_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);

    if (!team) {
        printf("team not found\n");
        return -1;
    }
    if (!team || is_user_subscribed_to_team(server, user, team_uuid)) {
        printf("user already subscribed\n");
        return -1;
    }
    printf("team found\n");
    if (team->members == NULL) {
        printf("team members is null\n");
        team->members = user;
    } else {
        printf("team members is not null\n");
        while (team->members->next != NULL)
            team->members = team->members->next;
        team->members->next = user;
    }
    server_event_user_subscribed(team->uuid, user->uuid);
    dprintf(user->socket, "%s\n", team->uuid);
    return 0;
}

int unsubscribe_user_from_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);

    if (!team)
        return -1;
    if (!is_user_subscribed_to_team(server, user, team_uuid))
        return -1;
    while (team->members != NULL) {
        if (strcmp(team->members->uuid, user->uuid) == 0) {
            team->members = team->members->next;
            user->context_level = NO_CONTEXT;
            server_event_user_unsubscribed(team->uuid, user->uuid);
            return 0;
        }
        team->members = team->members->next;
    }
    return -1;
}
