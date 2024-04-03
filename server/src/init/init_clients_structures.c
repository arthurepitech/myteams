/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** init_structures
*/

#include "../../include/server_config.h"

void init_structures(server_t *server)
{
    server->users = malloc(sizeof(user_t) * MAX_CLIENTS);
    server->teams = malloc(sizeof(team_t) * MAX_TEAMS);
    for (int i = 0; i < MAX_CLIENTS; i++) {
        server->users[i].client_socket = 0;
        server->users[i].is_logged = false;
        server->users[i].is_connected = false;
        server->users[i].user_teams = malloc(sizeof(team_t) * MAX_TEAMS);
    }
    for (int i = 0; i < MAX_TEAMS; i++) {
        server->teams[i].team_members = malloc(sizeof(user_t) * MAX_CLIENTS);
        server->teams[i].team_channels =
            malloc(sizeof(channel_t) * MAX_CHANNELS);
    }
}
