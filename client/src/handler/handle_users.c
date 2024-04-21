/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_users
*/

#include "../../include/client_info.h"

void handle_users(client_t *client)
{
    char **response = NULL;
    int j = 1;
    int k = 2;

    if (client->is_logged == false) {
        client_error_unauthorized();
        return;
    }
    send_formatted_output(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    for (int i = 0; response[i] != NULL; i++) {
        if (i % 3 == 0 && response[i + 1] != NULL && response[i + 2] != NULL) {
            client_print_users(response[i], response[j], atoi(response[k]));
            j += 3;
            k += 3;
        }
    }
}
