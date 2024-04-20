/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribed
*/

#include "../../include/server_config.h"

char *my_output_update(char *output, const char *string_to_add)
{
    int i = 0;
    int j = 0;

    if (output == NULL)
        return (char *)string_to_add;
    for (i = 0; output[i] != '\0'; i++);
    for (j = 0; string_to_add[j] != '\0'; j++)
        output[i + j] = string_to_add[j];
    output[i + j] = '\0';
    return output;
}

char *get_info_of_subscribed_teams(team_t *team, user_t *user)
{
    char *output = NULL;
    user_t *current = team->members;

    if (current == NULL)
        return NULL;
    while (current != NULL) {
        if (strcmp(current->uuid, user->uuid) == 0) {
            output = my_output_update(output, team->uuid);
            output = my_output_update(output, ":");
            output = my_output_update(output, team->name);
            output = my_output_update(output, ":");
            output = my_output_update(output, team->description);
            return output;
        }
        current = current->next;
    }
    return NULL;
}

int scan_team_members(team_t *current, user_t *user)
{
    user_t *current_user = current->members;

    while (current_user != NULL) {
        if (strcmp(current_user->uuid, user->uuid) == 0)
            return 1;
        current_user = current_user->next;
    }
    return 0;
}

char *get_info_of_subscribed_client(user_t *user)
{
    char *output = NULL;

    while (user != NULL) {
        output = my_output_update(output, user->uuid);
        output = my_output_update(output, ":");
        output = my_output_update(output, user->name);
        output = my_output_update(output, ":");
        if (user->is_logged_in == true)
            output = my_output_update(output, "1");
        else
            output = my_output_update(output, "0");
        if (user->next != NULL)
            output = my_output_update(output, "|");
        user = user->next;
    }
    return output;
}

int specific_team(server_t *server, user_t *user, char **args)
{
    team_t *current = current = find_team_by_uuid(server, args[1]);

    if (current == NULL) {
        dprintf(user->socket, "error_unknown_team\n");
        return -1;
    } else {
        dprintf(user->socket, "%s",
            get_info_of_subscribed_client(current->members));
        return 0;
    }
}

int handle_subscribed(server_t *server, user_t *user, char **args)
{
    team_t *current = server->teams;
    char *text_to_send = malloc(sizeof(char) * 1000);

    if (args[1] != NULL)
        return specific_team(server, user, args);
    if (current == NULL)
        return -1;
    while (current != NULL) {
        if (scan_team_members(current, user) == 1) {
            text_to_send = my_output_update(text_to_send,
                get_info_of_subscribed_teams(current, user));
            text_to_send = my_output_update(text_to_send, "|");
        }
        current = current->next;
    }
    dprintf(user->socket, "%s", text_to_send);
    return 0;
}
