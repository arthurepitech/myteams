/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** create_handler
*/

#include "../../include/client_info.h"

void handle_create(client_t *client)
{
    char **response = NULL;

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    client_event_team_created(response[0], response[1], response[2]);
    //remplacer sa par un ensemble de if basé sur le contexte
}
