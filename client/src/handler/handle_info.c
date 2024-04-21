/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void short_info(client_t *client, char **response)
{
    if (client->context_level == CHANNEL_CONTEXT) {
        for (int i = 0; response[i] != NULL; i += 3)
            client_print_channel(response[i]
                , response[i + 1], response[i + 2]);
    }
    if (client->context_level == THREAD_CONTEXT) {
        for (int i = 0; response[i] != NULL; i += 5)
            client_print_thread(response[i], response[i + 1],
                convert_string_to_time(response[i + 2]), response[i + 3],
                response[i + 4]);
    }
}

void handle_info(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response == NULL || response[0] == NULL)
        return;
    if (client->context_level == NO_CONTEXT) {
        for (int i = 0; response[i] != NULL; i += 3)
            client_print_user(response[i], response[i + 1]
                , atoi(response[i + 2]));
    }
    if (client->context_level == TEAM_CONTEXT) {
        for (int i = 0; response[i] != NULL; i += 3)
            client_print_team(response[i], response[i + 1], response[i + 2]);
    }
    short_info(client, response);
    return;
}
