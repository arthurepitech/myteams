/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** update_use_team
*/

#include "../../include/server_config.h"

void update_use_team(server_t *server, user_t *user)
{
    team_t *team = server->teams;
    user_t *team_member;

    while (team != NULL) {
        if (team->uuid == user->current_team->uuid) {
            // team_member = team->members;
            // team = user->current_team;
            // team->members = team_member;
            return;
        }
        team = team->next;
    }
    server->teams = user->current_team;
}
