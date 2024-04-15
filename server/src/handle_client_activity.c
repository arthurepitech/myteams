/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_client_activity
*/

#include "../include/server_config.h"

void handle_client_disconnection(server_t *server, int i)
{
    close(server->users[i].socket);
    printf("Client disconnected, fd %d\n", server->users[i].socket);
    server->users[i].socket = 0;
}

void handle_client_activity(server_t *server, int i)
{
    char buffer[BUFFER_SIZE];
    int valread = read(server->users[i].socket, buffer, BUFFER_SIZE);

    if (valread == 0) {
        handle_client_disconnection(server, i);
    } else {
        buffer[valread] = '\0';
        printf("Client: %d sent message: %s",
            server->users[i].socket, buffer);
    }
}
