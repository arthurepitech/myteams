/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** utility_functions
*/

#include "../include/client_functions.h"
#include <uuid/uuid.h>

void send_to_server(int sockfd, const char *message)
{
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Failed to send message to server");
    }
}

void handle_other_commands(int sockfd, char *buffer, char *command, fd_set read_fds)
{
    char **response;

    response = NULL;
    if (strcmp(command, "/users") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            response = receive_from_server(sockfd);
        }
        client_print_users(response[0], response[1], atoi(response[2]));
    } else if (strcmp(command, "/messages") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            response = receive_from_server(sockfd);
        }
        time_t timeValue = (time_t)strtol(response[1], NULL, 10);
        client_private_message_print_messages(response[0], timeValue, response[2]);
    } else if (strcmp(command, "/send") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            response = receive_from_server(sockfd);
        }
        client_event_private_message_received(response[0], response[1]);
    } else if (strcmp(command, "/user") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            response = receive_from_server(sockfd);
        }
        client_print_user(response[0], response[1], atoi(response[2]));
    } else {
        printf("Unknown command\n");
    }
}

