/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_unsubscribe
*/

#include "../../include/server_config.h"

int handle_unsubscribe(server_t *server, user_t *user, char **args)
{
    team_t *team;

    team = find_team_by_uuid(server, args[1]);
    if (team) {
        printf("Unsubscribing user from team\n");
        unsubscribe_user_from_team(server, user, team->uuid);
    } else {
        write(user->socket, "Invalid UUID\n", 13);
        return -1;
    }
    return 0;
}
