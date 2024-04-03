/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_client_activity
*/

#include "../include/server_config.h"

void handle_client_disconnection(server_t *server, int i)
{
    close(SU_SOCKET(i));
    printf("Client disconnected, fd %d\n", SU_SOCKET(i));
    SU_SOCKET(i) = 0;
}

void handle_client_activity(server_t *server, int i)
{
    char buffer[BUFFER_SIZE];
    int valread = read(SU_SOCKET(i), buffer, BUFFER_SIZE);

    if (valread == 0) {
        handle_client_disconnection(server, i);
    } else {
        buffer[valread] = '\0';
        printf("Client: %d sent message: %s",
            SU_SOCKET(i), buffer);
    }
}
