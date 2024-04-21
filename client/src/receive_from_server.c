/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** receive_from_server
*/

#include "../include/client_info.h"

char **get_tab(char *str)
{
    char **tab = malloc(sizeof(char *) * 100);
    char *token;
    int t = 0;

    if (str == NULL)
        return NULL;
    while ((token = strtok(str, ";\n")) != NULL) {
        tab[t] = malloc(strlen(token) + 1);
        strcpy(tab[t], token);
        t++;
        str = NULL;
    }
    if (t < 100)
        tab[t] = NULL;
    return tab;
}

int get_number_of_elements(char *array)
{
    int num_elements = 0;

    if (array == NULL || array[0] == '\0')
        return 0;
    for (int i = 0; array[i] != '\0'; i++) {
        if (array[i] == ';' || array[i] == '\n')
            num_elements++;
    }
    return num_elements + 1;
}

char **receive_from_server(int sockfd)
{
    char buffer[1024];
    int bytes_received = recv(sockfd, buffer
        , sizeof(buffer) - 1, 0);
    int num_elements = get_number_of_elements(buffer);
    char **response = NULL;

    if (num_elements < 0) {
        return NULL;
    } else {
        response = malloc(num_elements * sizeof(char *));
    }
    if (bytes_received <= 0) {
        printf("Server has closed the connection\n");
        return NULL;
    } else {
        response = get_tab(buffer);
    }
    return response;
}
