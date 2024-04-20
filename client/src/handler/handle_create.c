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

    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (client->context_level == NO_CONTEXT)
        client_event_team_created(response[0], response[1], response[2]);
    if (client->context_level == TEAM_CONTEXT)
        client_event_channel_created(response[0], response[1], response[2]);
    if (client->context_level == CHANNEL_CONTEXT)
        client_event_thread_created(response[0], response[1]
        , convert_string_to_time(response[2]), response[3], response[4]);
    if (client->context_level == THREAD_CONTEXT)
        client_event_thread_reply_received(response[0], response[1], response[2],
            response[3]);
}
