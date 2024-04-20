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

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response == NULL)
        return;
        
}