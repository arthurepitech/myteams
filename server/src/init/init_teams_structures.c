/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** init_teams_structures
*/

#include "../../include/server_config.h"

void init_users(server_t *server)
{
    server->users = malloc(sizeof(user_t) * MAX_CLIENTS);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        server->users[i].client_socket = 0;
        server->users[i].is_logged = false;
        server->users[i].is_connected = false;
        server->users[i].user_teams = malloc(sizeof(team_t) * MAX_TEAMS);
    }
}

void init_teams(server_t *server, int i)
{
    for (int j = 0; j < MAX_TEAMS; j++) {
        server->users[i].user_teams[j].team_members =
            malloc(sizeof(user_t) * MAX_CLIENTS);
        server->users[i].user_teams[j].team_channels =
            malloc(sizeof(channel_t) * MAX_CHANNELS);
    }
}
