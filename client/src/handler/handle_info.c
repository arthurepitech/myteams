/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void handle_info(client_t *client)
{
    char **response = NULL;
    
    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (client->context_level == NO_CONTEXT) {
        for (int i = 0, j = 1, k = 2; response[i] != NULL; i += 3, j += 3, k += 3)
            client_print_user(response[i], response[j], atoi(response[k]));
    }
    if (client->context_level == TEAM_CONTEXT) {
        for (int i = 0, j = 1, k = 2; response[i] != NULL; i += 3, j += 3, k += 3)
            client_print_team(response[i], response[j], response[k]);
    }
    if (client->context_level == CHANNEL_CONTEXT) {
        for (int i = 0, j = 1, k = 2; response[i] != NULL; i += 3, j += 3, k += 3)
            client_print_channel(response[i], response[j], response[k]);
    }
    if (client->context_level == THREAD_CONTEXT) {
        for (int i = 0, j = 1, k = 2, a = 3, b = 4; response[i] != NULL; i += 5, j += 5, k += 5, a += 5, b += 5)
            client_print_thread(response[i], response[j], convert_string_to_time(response[k]), response[a], response[b]);
    }
    return;
}
