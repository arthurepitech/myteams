/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_client_activity
*/

#include "../server_config.h"

void manage_client_input(server_t *server, int i, char *buffer, int valread)
{
    for (int j = 0; j < MAX_CLIENTS; j++) {
        if (server->client_sockets[j] != 0 && j != i) {
            send(server->client_sockets[j], buffer, valread, 0);
        }
    }
}

void handle_client_disconnection(server_t *server, int i)
{
    close(server->client_sockets[i]);
    printf("Client disconnected, fd %d\n", server->client_sockets[i]);
    server->client_sockets[i] = 0;
}

void handle_client_activity(server_t *server, int i)
{
    char buffer[BUFFER_SIZE];
    int valread = read(server->client_sockets[i], buffer, BUFFER_SIZE);

    if (valread == 0) {
        handle_client_disconnection(server, i);
    } else {
        buffer[valread] = '\0';
        printf("Client: %d sent message: %s",
            server->client_sockets[i], buffer);
        manage_client_input(server, i, buffer, valread);
    }
}
