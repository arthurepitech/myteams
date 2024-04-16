/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** remove_user_from_list
*/

#include "../../include/server_config.h"

void remove_user_from_list(server_t *server, user_t *user)
{
    user_t **indirect = &server->users;

    while (*indirect != user)
        indirect = &(*indirect)->next;
    *indirect = user->next;
}
