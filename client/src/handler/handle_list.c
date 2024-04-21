/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void process_no_context(char **response)
{
    for (int i = 0; response[i] != NULL; i += 3) {
        if (response[i + 1] == NULL || response[i + 2] == NULL)
            break;
        client_print_teams(response[i], response[i + 1], response[i + 2]);
    }
}

void process_team_context(char **response)
{
    for (int i = 0; response[i] != NULL; i += 3) {
        if (response[i + 1] == NULL || response[i + 2] == NULL)
            break;
        client_team_print_channels(response[i]
            , response[i + 1], response[i + 2]);
    }
}

void process_channel_context(char **response)
{
    for (int i = 0; response[i] != NULL; i += 3) {
        if (response[i + 1] == NULL || response[i + 2] == NULL)
            break;
        client_channel_print_threads(response[i], response[i + 1],
            convert_string_to_time(response[i + 2]), response[i + 3]
            , response[i + 4]);
    }
}

void process_thread_context(char **response)
{
    for (int i = 0; response[i] != NULL; i += 5) {
        if (response[i + 1] == NULL || response[i + 2] == NULL
            || response[i + 3] == NULL)
            break;
        client_thread_print_replies(response[i], response[i + 1]
            , convert_string_to_time(response[i + 2]), response[i + 3]);
    }
}

void handle_list(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response == NULL || response[0] == NULL)
        return;
    if (client->context_level == NO_CONTEXT)
        process_no_context(response);
    if (client->context_level == TEAM_CONTEXT)
        process_team_context(response);
    if (client->context_level == CHANNEL_CONTEXT)
        process_channel_context(response);
    if (client->context_level == THREAD_CONTEXT)
        process_thread_context(response);
}
