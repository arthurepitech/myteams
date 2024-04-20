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

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (response == NULL)
        return;
    if (strcmp(response[0], "NO_USER") == 0)
        client_error_unknown_user(response[1]);
    client_private_message_print_messages(response[0],
        convert_string_to_time(response[1]), response[2]);
}
