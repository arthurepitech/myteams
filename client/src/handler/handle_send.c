/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_send
*/

#include "../../include/client_info.h"

void handle_send(client_t *client)
{
    char **response = NULL;

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response == NULL)
        return;
    if (strcmp(response[0], "NO_USER") == 0)
        client_error_unknown_user(response[1]);
    client_event_private_message_received(response[0], response[1]);
}
