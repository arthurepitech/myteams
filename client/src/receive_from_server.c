/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** receive_from_server
*/

#include "../include/client_info.h"

char **check_error(char **response)
{
    if (strcmp(response[0], "error_unauthorized\n") == 0) {
        client_error_unauthorized();
        return NULL;
    }
    if (strcmp(response[0], "error_unknown_team\n") == 0) {
        client_error_unknown_user(response[1]);
        return NULL;
    }
    if (strcmp(response[0], "error_unknown_team\n") == 0) {
        client_error_unknown_team(response[1]);
        return NULL;
    }
    if (strcmp(response[0], "error_already_exist\n") == 0) {
        client_error_already_exist();
        return NULL;
    }
    return response;
}

char **get_tab(char *str)
{
    char **tab = malloc(sizeof(char *) * 100);
    char *token;
    int t = 0;

    if (str == NULL)
        return NULL;
    for (; (token = strtok(str, ";\n")); t++) {
        tab[t] = malloc(strlen(token) + 1);
        strcpy(tab[t], token);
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
    response = check_error(response);
    return response;
}
