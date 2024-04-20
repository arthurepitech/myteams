/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void handle_users(client_t *client)
{
    char **response = NULL;

    if (client->is_logged == false) {
        client_error_unauthorized();
        return;
    }

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    client_print_users(response[0], response[1], response[2]);
}