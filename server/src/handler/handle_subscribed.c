/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribed
*/

#include "../../include/server_config.h"

int is_user_in_team(team_t *team, user_t *user)
{
    for (user_t *member = team->members; member != NULL;
        member = member->next) {
        if (strcmp(member->uuid, user->uuid) == 0) {
            return 1;
        }
    }
    return 0;
}

void append_team_info(team_t *team, char *output, size_t max_size)
{
    char buffer[256];

    snprintf(buffer, sizeof(buffer), "%s;%s;%s\n"
        , team->uuid, team->name, team->description);
    if (strlen(output) + strlen(buffer) < max_size) {
        strncat(output, buffer, strlen(buffer));
    }
}

void list_all_teams(server_t *server, user_t *user)
{
    char output[1024] = "";

    if (server->teams == NULL)
        return;
    for (team_t *current = server->teams; current != NULL;
        current = current->next) {
        if (is_user_in_team(current, user)) {
            append_team_info(current, output, sizeof(output));
        }
    }
    if (strlen(output) > 0) {
        send_formatted_output(user->socket, output);
    }
}

void list_subscribed_users_of_team(server_t *server, user_t *user
    , const char *team_uuid)
{
    team_t *team = find_team_by_uuid(server, team_uuid);
    user_t *current = team->members;
    char output[1024] = {0};
    char buffer[256];

    while (current != NULL) {
        if (current->is_logged_in == true) {
            snprintf(buffer, sizeof(buffer), "%s;%s;1\n", current->uuid
                , current->name);
        } else {
            snprintf(buffer, sizeof(buffer), "%s;%s;0\n", current->uuid
                , current->name);
        }
        strncat(output, buffer, sizeof(output) - strlen(output) - 1);
        current = current->next;
    }
    send_formatted_output(user->socket, output);
}

int handle_subscribed(server_t *server, user_t *user, char **args)
{
    char message[256];

    printf("[%s]", args[1]);
    if (args[1] == NULL) {
        list_all_teams(server, user);
    } else {
        if (find_team_by_uuid(server, args[1]) == NULL) {
            snprintf(message, sizeof(message)
                , "error_unknown_team;%s\n", args[1]);
            send_formatted_output(user->socket, message);
            return -1;
        }
        list_subscribed_users_of_team(server, user, args[1]);
    }
    return 0;
}
