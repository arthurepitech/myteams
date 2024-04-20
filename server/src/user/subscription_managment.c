/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** subscription_managment
*/

#include "../../include/server_config.h"

int is_user_subscribed_to_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    user_t *current_member;

    if (!team)
        return -1;

    current_member = team->members;
    while (current_member != NULL) {
        if (strcmp(current_member->uuid, user->uuid) == 0)
            return 1;
        current_member = current_member->next;
    }
    return 0;
}

int subscribe_user_to_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    user_t *last_member;
    char message[256];

    if (!team) {
        snprintf(message, sizeof(message), "error_unknown_team;%s\n", team_uuid);
        send_formatted_output(user->socket, message);
        return -1;
    }
    last_member = team->members;
    if (last_member == NULL) {
        team->members = user;
    } else {
        while (last_member->next != NULL)
            last_member = last_member->next;
        last_member->next = user;
    }
    server_event_user_subscribed(team->uuid, user->uuid);
    snprintf(message, sizeof(message), "%s;%s\n", user->uuid, team->uuid);
    send_formatted_output(user->socket, message);
    return 0;
}

int unsubscribe_user_from_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    user_t *prev_member = NULL;
    user_t *current_member;
    char message[256];

    if (!team || !is_user_subscribed_to_team(server, user, team_uuid))
        return -1;
    current_member = team->members;
    while (current_member != NULL) {
        if (strcmp(current_member->uuid, user->uuid) == 0) {
            if (prev_member == NULL) {
                team->members = current_member->next;
            } else {
                prev_member->next = current_member->next;
            }
            current_member->context_level = NO_CONTEXT;
            server_event_user_unsubscribed(team->uuid, user->uuid);
            snprintf(message, sizeof(message), "%s;%s\n", user->uuid, team->uuid);
            send_formatted_output(user->socket, message);
            return 0;
        }
        prev_member = current_member;
        current_member = current_member->next;
    }
    return -1;
}
