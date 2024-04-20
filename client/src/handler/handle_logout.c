/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_logout
*/

#include "../../include/client_info.h"

void handle_logout(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    client_event_logged_out(response[0], response[1]);
    client->is_logged = false;
}
