/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** close_users_channels
*/

#include "../../include/server_config.h"

void close_ut_threads_comments(server_t *server, int *rank)
{
    if (my_intlen(rank) != 4) {
        printf("Close threads: invalid rank array\n");
        return;
    }
    if (my_intlen(rank) == 4) {
        for (int i = 0; i < MAX_MESSAGES; i++) {
            rank[4] = i;
            free(SU_TEAMR(rank[0], rank[1]).TC_THR(rank[2])->
                thread_comments[rank[3]].replies);
        }
        free(SU_TEAMR(rank[0], rank[1]).TC_THR(rank[2])->thread_comments);
    }
}

void close_user_team_threads(server_t *server, int *rank)
{
    if (my_intlen(rank) != 3) {
        printf("Close threads: invalid rank array\n");
        return;
    }
    if (my_intlen(rank) == 3) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            rank[3] = i;
            close_ut_threads_comments(server, rank);
        }
        free(SU_TEAMR(rank[0], rank[1]).TC_THR(rank[2]));
    }
}

void close_users_team_channels(server_t *server, int *rank)
{
    if (my_intlen(rank) != 2) {
        printf("Close channels: invalid rank array\n");
        return;
    }
    if (my_intlen(rank) == 2) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            rank[2] = i;
            close_user_team_threads(server, rank);
        }
        free(SU_TEAMR(rank[0], rank[1]).team_channels);
    }
}
