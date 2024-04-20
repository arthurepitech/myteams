/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_subscribe
*/

#include "../../include/client_info.h"

void handle_subscribe(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (strncmp(response[0], "error_unknown_team", 18) == 0)
        client_error_unknown_team(response[1]);
    client_print_subscribed(response[0], response[1]);
    return;
}
