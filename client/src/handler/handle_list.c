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
        client_team_print_channels(response[i], response[i + 1], response[i + 2]);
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
    switch (client->context_level) {
        case NO_CONTEXT:
            process_no_context(response);
            break;
        case TEAM_CONTEXT:
            process_team_context(response);
            break;
        case CHANNEL_CONTEXT:
            process_channel_context(response);
            break;
        case THREAD_CONTEXT:
            process_thread_context(response);
            break;
        default:
            break;
    }
}


// void handle_list(client_t *client)
// {
//     char **response = NULL;

//     send_formatted_output(client->sockfd, client->buffer);
//     response = receive_from_server(client->sockfd);
//     if (client->context_level == NO_CONTEXT) {
//         for (int i = 0, j = 1, k = 2; response[i] != NULL; i += 3, j += 3, k += 3)
//             client_print_user(response[i], response[j], atoi(response[k]));
//     }
//     if (client->context_level == TEAM_CONTEXT) {
//         for (int i = 0, j = 1, k = 2; response[i] != NULL; i += 3, j += 3, k += 3)
//             client_print_team(response[i], response[j], response[k]);
//     }
//     if (client->context_level == CHANNEL_CONTEXT) {
//         for (int i = 0, j = 1, k = 2; response[i] != NULL; i += 3, j += 3, k += 3)
//             client_print_channel(response[i], response[j], response[k]);
//     }
//     if (client->context_level == THREAD_CONTEXT) {
//         for (int i = 0, j = 1, k = 2, a = 3, b = 4; response[i] != NULL; i += 5, j += 5, k += 5, a += 5, b += 5)
//             client_print_thread(response[i], response[j], convert_string_to_time(response[k]), response[a], response[b]);
//     }
// }
