/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_unsubscribe
*/

#include "../../include/server_config.h"

int handle_unsubscribe(server_t *server, user_t *user, char **args)
{
    team_t *team = find_team_by_uuid(server, args[1]);
    char buffer[1024];

    if (!team) {
        snprintf(buffer, sizeof(buffer), "error_unknown_team;%s\n", args[1]);
        send_formatted_output(user->socket, buffer);
        return -1;
    }
    unsubscribe_user_from_team(server, user, team->uuid);
    return 0;
}
