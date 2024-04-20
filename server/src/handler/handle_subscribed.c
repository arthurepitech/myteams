/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribed
*/

#include "../../include/server_config.h"


void send_error_unknown_team(int socket, const char *team_uuid)
{
    char message[256];
    snprintf(message, sizeof(message), "error_unknown_team;%s\n", team_uuid);
    send_formatted_output(socket, message);
}

void list_all_teams(server_t *server, user_t *user)
{
    team_t *current = server->teams;
    char output[1024] = {0};
    char buffer[256];

    while (current != NULL) {
        snprintf(buffer, sizeof(buffer), "%s;%s;%s\n", current->uuid
            , current->name, current->description);
        strncat(output, buffer, sizeof(output) - strlen(output) - 1);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

void list_subscribed_users_of_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    user_t *current = NULL;
    char output[1024] = {0};
    char buffer[256];

    if (!team) {
        send_error_unknown_team(user->socket, team_uuid);
        return;
    }
    current = team->members;
    while (current != NULL) {
        snprintf(buffer, sizeof(buffer), "%s;%s;%d\n", current->uuid
            , current->name, current->is_logged_in);
        strncat(output, buffer, sizeof(output) - strlen(output) - 1);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

int handle_subscribed(server_t *server, user_t *user, char **args)
{
    if (args[1] == NULL) {
        list_all_teams(server, user);
    } else {
        list_subscribed_users_of_team(server, user, args[1]);
    }
    return 0;
}
