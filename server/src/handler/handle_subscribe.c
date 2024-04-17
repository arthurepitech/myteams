/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribe
*/

#include "../../include/server_config.h"

int handle_subscribe(server_t *server, user_t *user, char **args)
{
    team_t *team;

    team = find_team_by_uuid(server, args[1]);
    if (team) {
        subscribe_user_to_team(server, user, args[1]);
    } else {
        write(user->socket, "Invalid UUID\n", 13);
        return -1;
    }
    return 0;
}
