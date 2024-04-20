/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void handle_list(client_t *client)
{
    char **response = NULL;

    if (client->is_logged == false) {
        client_error_unauthorized();
        return;
    }

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    // commande correspondante
}