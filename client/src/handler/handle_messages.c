/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_messages
*/

#include "../../include/client_info.h"

void handle_messages(client_t *client)
{
    char **response = NULL;

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response == NULL)
        return;
    if (response[0] == "NO_USER")
        client_error_unknown_user(response[1]);
    client_private_message_print_messages(response[0], response[1], response[2]);
}
