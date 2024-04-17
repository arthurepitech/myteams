/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribed
*/

#include "../../include/server_config.h"

void print_info(user_t *user, team_t *current)
{
    dprintf(user->socket, "Team name: %s\n", current->name);
    dprintf(user->socket, "Team description: %s\n", current->description);
    dprintf(user->socket, "Team uuid: %s\n", current->uuid);
}

void check_current(user_t *user, team_t *current, char **args)
{
    if (args[1] == NULL) {
        print_info(user, current);
        current = current->next;
    } else if (strncmp(current->uuid, args[1], 37) == 0) {
        print_info(user, current);
        return 0;
    } else {
        current = current->next;
    }
}

int handle_subscribed(server_t *server, user_t *user, char **args)
{
    team_t *current = user->subscribed_teams;

    if (current == NULL) {
        write(user->socket, "You are not subscribed to any team\n", 36);
        return -1;
    }
    while (current != NULL) {
        check_current(user, current, args);
    }
    return 0;
}
