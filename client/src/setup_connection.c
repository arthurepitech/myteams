/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** setup_connection
*/

#include "../include/client_info.h"

int setup_connection(void)
{
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("Cannot create socket");
        return -1;
    }
    return sockfd;
}
