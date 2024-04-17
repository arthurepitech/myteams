/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_client_activity
*/

#include "../include/server_config.h"

void handle_client_activity(server_t *server, user_t *user)
{
    char *buffer = malloc(sizeof(char) * BUFFER_SIZE);
    int valread;

    if (user->socket <= 0)
        return;
    valread = read(user->socket, buffer, BUFFER_SIZE);
    if (valread == 0) {
        server_event_user_logged_out(user->uuid);
        close_user(user);
    } else if (valread > 0) {
        buffer[valread] = '\0';
        dispatch_command(server, user, buffer);
    } else {
        perror("read error");
    }
}
