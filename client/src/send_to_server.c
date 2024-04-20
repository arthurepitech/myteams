/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** send_to_server
*/

#include "../include/client_info.h"

void send_to_server(int sockfd, const char *message)
{
    size_t length = strlen(message);
    char *new_message = malloc(sizeof(char) * (length + 1));
    int j = 0;
    int in_space = 1;

    for (size_t i = 0; i < length; i++) {
        if (message[i] != ' ') {
            new_message[j++] = message[i];
            in_space = 0;
        } else if (!in_space) {
            new_message[j++] = message[i];
            in_space = 1;
        }
    }
    if (j > 0 && new_message[j - 1] == ' ')
        j--;
    new_message[j] = '\0';
    if (send(sockfd, new_message, j, 0) < 0) {
        perror("Failed to send message to server");
    }
    free(new_message);
}
