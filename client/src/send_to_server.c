/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** send_to_server
*/

#include "../include/client_info.h"

void send_to_server(int sockfd, const char *message)
{
    char *new_message = malloc(sizeof(char) * strlen(message) + 2);
    int i = 0;
    for (; message[i] != '\0'; i++)
        new_message[i] = message[i];
    new_message[i] = ' ';
    new_message[i + 1] = '\0';
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Failed to send message to server");
    }
}
