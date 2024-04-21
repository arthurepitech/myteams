/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribed
*/

#include "../../include/client_info.h"

void handle_subscribed(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response[0] == NULL || response[1] == NULL || response[2] == NULL)
        return;
    if (strncmp(response[0], "error_unknown_team", 18) == 0)
        client_error_unknown_team(response[1]);
    client_print_teams(response[0], response[1], response[2]);
    return;
}
