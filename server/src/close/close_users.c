/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** close_users
*/

#include "../../include/server_config.h"

void close_users_team_members(server_t *server, int *rank)
{
    if (my_intlen(rank) != 2) {
        printf("Close users: invalid rank array\n");
        return;
    }
    if (my_intlen(rank) == 2) {
        free(SU_TEAMR(rank[0], rank[1]).team_members);
    }
}

void close_user_teams(server_t *server, int *rank)
{
    if (my_intlen(rank) != 1) {
        printf("Close teams: invalid rank array\n");
        return;
    }
    if (my_intlen(rank) == 1) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            rank[1] = i;
            close_users_team_members(server, rank);
            close_users_team_channels(server, rank);
        }
        free(SU_TEAM(rank[0]));
    }
}
