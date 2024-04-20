/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_use
*/

#include "../../include/client_info.h"

void handle_use(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response[0] == NULL) {
        client_error_unauthorized();
        return;
    }
    if (strncmp(response[0], "TEAM_CONTEXT", 11) == 0)
        client->context_level = TEAM_CONTEXT;
    if (strncmp(response[0], "CHANNEL_CONTEXT", 14) == 0)
        client->context_level = CHANNEL_CONTEXT;
    if (strncmp(response[0], "THREAD_CONTEXT", 13) == 0)
        client->context_level = THREAD_CONTEXT;
    if (strncmp(response[0], "NO_CONTEXT", 10) == 0)
        client->context_level = NO_CONTEXT;
    return;
}
