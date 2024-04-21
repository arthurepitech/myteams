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

int is_user_in_team(team_t *team, user_t *user)
{
    for (user_t *member = team->members; member != NULL; member = member->next) {
        if (strcmp(member->uuid, user->uuid) == 0) {
            return 1;  // User found in team
        }
    }
    return 0;  // User not found
}


void append_team_info(team_t *team, char *output, size_t max_size)
{
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "%s;%s;%s\n", team->uuid, team->name, team->description);
    if (strlen(output) + strlen(buffer) < max_size) {
        strncat(output, buffer, strlen(buffer));
    } else {
        // Here you could handle the case where there is not enough space.
        // For instance, logging an error, sending current output, or dynamically resizing the buffer.
    }
}

void list_all_teams(server_t *server, user_t *user)
{
    char output[1024] = "";

    if (server->teams == NULL)
        return;
    for (team_t *current = server->teams; current != NULL; current = current->next) {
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
    user_t *current = NULL;
    char output[1024] = {0};
    char buffer[256];

    if (!team) {
        send_error_unknown_team(user->socket, team_uuid);
        return;
    }
    current = team->members;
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
    if (args[1] == NULL) {
        list_all_teams(server, user);
    } else {
        list_subscribed_users_of_team(server, user, args[1]);
    }
    return 0;
}
