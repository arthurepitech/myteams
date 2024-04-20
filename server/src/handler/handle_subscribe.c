/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribe
*/

#include "../../include/server_config.h"

int handle_subscribe(server_t *server, user_t *user, char **args)
{
    subscribe_user_to_team(server, user, args[1]);
    return 0;
}
