/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** close_server
*/

#include "../../include/server_config.h"

void close_teams_channels(server_t *server, int *rank)
{
    for (int i = 0; i < MAX_CHANNELS; i++) {
        rank[1] = i;
        free(server->teams[rank[0]].team_channels[rank[1]].channel_threads);
    }
    free(server->teams[rank[0]].team_channels);
}

void close_teams_users(server_t *server, int *rank)
{
    for (int i = 0; i < MAX_CLIENTS; i++) {
        rank[1] = i;
        free(server->teams[rank[0]].team_members[rank[1]].user_teams);
    }
    free(server->teams[rank[0]].team_members);
}

void close_teams(server_t *server)
{
    int *rank = {0};

    for (int i = 0; i < MAX_TEAMS; i++) {
        rank[0] = i;
        close_teams_users(server, rank);
        close_teams_channels(server, rank);
    }
    free(server->teams);
}

void close_users(server_t *server)
{
    int *rank = {0};

    for (int i = 0; i < MAX_CLIENTS; i++) {
        rank[0] = i;
        if (SU_SOCKET(i) > 0)
            close(SU_SOCKET(i));
            close_user_teams(server, rank);
    }
    free(server->users);
}

void close_server(server_t *server)
{
    close(server->sockfd);
    close_users(server);
    close_teams(server);
    free(server);
}
