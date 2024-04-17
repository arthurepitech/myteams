/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** subscription_managment
*/

#include "../../include/server_config.h"

int is_user_subscribed_to_team(user_t *user, const char *team_uuid)
{
    team_t *current = user->subscribed_teams;

    while (current != NULL) {
        if (strcmp(current->uuid, team_uuid) == 0)
            return 1;
        current = current->next;
    }
    return 0;
}

int subscribe_user_to_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    team_t *current;

    if (!team)
        return -1;
    if (is_user_subscribed_to_team(user, team_uuid))
        return -1;
    if (user->subscribed_teams == NULL) {
        user->subscribed_teams = team;
        server_event_user_subscribed(team->uuid, user->uuid);
        return 0;
    } else {
        current = user->subscribed_teams;
        while (current->next != NULL)
            current = current->next;
        current->next = team;
    }
    server_event_user_subscribed(team->uuid, user->uuid);
    return 0;
}

int check_user_unsubscribe_input(team_t *current, team_t *prev
    , user_t *user, const char *team_uuid)
{
    if (strcmp(current->uuid, team_uuid) == 0) {
        if (prev == NULL)
            user->subscribed_teams = current->next;
        else
            prev->next = current->next;
        return 0;
    }
    prev = current;
    current = current->next;
    return -1;
}

int unsubscribe_user_from_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    team_t *current = user->subscribed_teams;
    team_t *prev = NULL;

    if (!team)
        return -1;
    if (!is_user_subscribed_to_team(user, team_uuid))
        return -1;
    while (current != NULL) {
        if (check_user_unsubscribe_input(current, prev, user, team_uuid) == 0)
            server_event_user_unsubscribed(team->uuid, user->uuid);
    }
    return -1;
}
