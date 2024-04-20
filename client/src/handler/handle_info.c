/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

void handle_info(client_t *client)
{
    char **response = NULL;
    int i = 0;
    int j = 1;
    int k = 2;
    int a = 3;
    int b = 4;

    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    if (client->context_level == NO_CONTEXT) {
        for (int z = 0; response[z + 2] != NULL; z += 3) {
            client_print_user(response[i], response[j], response[k]);
            i += 3;
            j += 3;
            k += 3;
        }
        i = 0;
        j = 1;
        k = 2;
    }
    if (client->context_level == TEAM_CONTEXT) {
        for (int z = 0; response[z + 2] != NULL; z += 3) {
            client_print_team(response[i], response[j], response[k]);
            i += 3;
            j += 3;
            k += 3;
        }
        i = 0;
        j = 1;
        k = 2;
    }
    if (client->context_level == CHANNEL_CONTEXT) {
        for (int z = 0; response[z + 2] != NULL; z += 3) {
            client_print_channel(response[i], response[j], response[k]);
            i += 3;
            j += 3;
            k += 3;
        }
        i = 0;
        j = 1;
        k = 2;
    }
    if (client->context_level == THREAD_CONTEXT) {
        for (int z = 0; response[z + 4] != NULL; z += 5) {
            client_print_thread(response[i], response[j], response[k]
                , response[a], response[b]);
            i += 3;
            j += 3;
            k += 3;
        }
    }
    return;
}
