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
    user_t *last_member = team->members;
    char message[256];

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

static void remove_user_from_team(user_t **team_members
    , user_t *to_remove, user_t *prev_member)
{
    if (prev_member) {
        prev_member->next = to_remove->next;
    } else {
        *team_members = to_remove->next;
    }
}

int unsubscribe_user_from_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    user_t *prev_member = NULL;
    user_t *current_member = team->members;
    char message[256];

    if (!team || !is_user_subscribed_to_team(server, user, team_uuid))
        return -1;
    while (current_member != NULL) {
        if (strcmp(current_member->uuid, user->uuid) == 0) {
            remove_user_from_team(&team->members, current_member, prev_member);
            server_event_user_unsubscribed(team->uuid, user->uuid);
            snprintf(message, sizeof(message), "%s;%s\n"
                , user->uuid, team->uuid);
            send_formatted_output(user->socket, message);
            return 0;
        }
        prev_member = current_member;
        current_member = current_member->next;
    }
    return -1;
}
