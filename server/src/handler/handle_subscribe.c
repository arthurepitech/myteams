/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribe
*/

#include "../../include/server_config.h"

int handle_subscribe(server_t *server, user_t *user, char **args)
{
    team_t *team = find_team_by_uuid(server, args[1]);
    char message[256];

    if (!team) {
        snprintf(message, sizeof(message), "error_unknown_team;%s\n", args[1]);
        send_formatted_output(user->socket, message);
        return -1;
    }
    subscribe_user_to_team(server, user, args[1]);
    return 0;
}
