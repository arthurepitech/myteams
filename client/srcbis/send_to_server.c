/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** send_to_server
*/

#include "../include/client_info.h"

void send_to_server(int sockfd, const char *message)
{
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Failed to send message to server");
    }
}
