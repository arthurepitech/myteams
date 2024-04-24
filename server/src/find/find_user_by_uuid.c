/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** find_user_by_uuid
*/

#include "../../include/server_config.h"

user_t *find_user_by_uuid(server_t *server, const char *uuid)
{
    user_t *current = server->users;

    if (uuid == NULL)
        return NULL;
    while (current != NULL) {
        if (strcmp(current->uuid, uuid) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}
