/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void clear_buffer(char *buffer)
{
    for (int i = 0; i < 1024; i++)
        buffer[i] = '\0';
}

void handle_login(client_t *client)
{
    char **response = NULL;

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    client_event_logged_in(response[0], response[1]);
    client->is_logged = true;
}
