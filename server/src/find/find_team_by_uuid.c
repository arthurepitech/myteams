/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** find_team_by_uuid
*/

#include "../../include/server_config.h"

team_t *find_team_by_uuid(server_t *server, const char *team_uuid)
{
    team_t *current = server->teams;

    if (team_uuid == NULL)
        return NULL;
    while (current != NULL) {
        if (strncmp(current->uuid, team_uuid, 36) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}
