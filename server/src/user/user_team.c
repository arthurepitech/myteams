/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** user_team.c
*/

#include "../../include/server_config.h"

team_t *set_new_subscription(team_t *team)
{
    team_t *new_subscription = malloc(sizeof(team_t));

    if (!new_subscription) {
        perror("Allocation error for new subscription");
        return NULL;
    }
    strncpy(new_subscription->uuid, team->uuid, UUID_STR_LEN);
    strncpy(new_subscription->name, team->name, MAX_NAME_LENGTH);
    strncpy(new_subscription->description, team->description
        , MAX_DESCRIPTION_LENGTH);
    new_subscription->members = NULL;
    new_subscription->channels = NULL;
    new_subscription->next = NULL;
    return new_subscription;
}

team_t *subscribe_user_to_team(user_t *user, team_t *team)
{
    team_t *current_team = user->subscribed_teams;
    team_t *new_subscription = malloc(sizeof(team_t));

    if (!user || !team)
        return NULL;
    while (current_team != NULL) {
        if (strcmp(current_team->uuid, team->uuid) == 0)
            return NULL;
        current_team = current_team->next;
    }
    new_subscription = set_new_subscription(team);
    new_subscription->next = user->subscribed_teams;
    user->subscribed_teams = new_subscription;
    server_event_user_subscribed(team->uuid, user->uuid);
    return new_subscription;
}

bool unsubscribe_user_from_team(user_t *user, team_t *team)
{
    team_t **curr = &(user->subscribed_teams);
    team_t *temp;

    if (!user || !team)
        return false;
    while (*curr != NULL) {
        if (strcmp((*curr)->uuid, team->uuid) == 0) {
            temp = *curr;
            *curr = (*curr)->next;
            free(temp);
            server_event_user_unsubscribed(team->uuid, user->uuid);
            return true;
        }
        curr = &((*curr)->next);
    }
    return false;
}
