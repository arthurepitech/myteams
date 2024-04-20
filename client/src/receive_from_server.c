/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** receive_from_server
*/

#include "../include/client_info.h"

int get_num_elements(char *array)
{
    int num_elements = 0;

    for (int i = 0; array[i] != '\0'; i++) {
        if (array[i] == ':')
            num_elements++;
    }
    return num_elements + 1;
}

char **receive_from_server(int sockfd)
{
    char buffer[1024];
    int bytes_received;

    bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (bytes_received < 0) {
        perror("Failed to receive data from server");
        return NULL;
    } else if (bytes_received == 0) {
        printf("Server has closed the connection\n");
        return NULL;
    } else {
        buffer[bytes_received] = '\0'; // Null-terminate the string
        int num_elements = get_num_elements(buffer);
        char **response = malloc(num_elements * sizeof(char *));
        if (response == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            return NULL;
        }
        char *token = strtok(buffer, ":");
        for (int i = 0; i < num_elements; i++) {
            response[i] = strdup(token);
            token = strtok(NULL, ":");
        }
        return response;
    }
}
