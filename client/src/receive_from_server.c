/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** receive_from_server
*/

#include "../include/client_info.h"

// int get_num_elements(char *array)
// {
//     int num_elements = 0;

//     for (int i = 0; array[i] != '\0'; i++) {
//         if (array[i] == ':')
//             num_elements++;
//     }
//     return num_elements + 1;
// }

// char **receive_from_server(int sockfd)
// {
//     char buffer[1024];
//     int bytes_received;

//     bytes_received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
//     if (bytes_received < 0) {
//         perror("Failed to receive data from server");
//         return NULL;
//     } else if (bytes_received == 0) {
//         printf("Server has closed the connection\n");
//         return NULL;
//     } else {
//         buffer[bytes_received] = '\0'; // Null-terminate the string
//         int num_elements = get_num_elements(buffer);
//         char **response = malloc(num_elements * sizeof(char *));
//         if (response == NULL) {
//             fprintf(stderr, "Memory allocation failed\n");
//             return NULL;
//         }
//         char *token = strtok(buffer, ":");
//         for (int i = 0; i < num_elements; i++) {
//             response[i] = strdup(token);
//             token = strtok(NULL, ":");
//         }
//         return response;
//     }
// }

#include <stdlib.h>
#include <string.h>

char **get_tab(char *str)
{
    if (str == NULL) {
        return NULL; // Handle null input string
    }

    // Allocate memory for pointers to tokens
    char **tab = malloc(sizeof(char *) * 100);
    if (tab == NULL) {
        return NULL; // Handle memory allocation failure
    }

    char *token;
    int t = 0;
    // Get the first token and then loop through the rest
    while ((token = strtok(str, ";\n")) != NULL) {
        tab[t] = malloc(strlen(token) + 1);
        strcpy(tab[t], token);
        t++;
        str = NULL;
    }

    // Ensure there's a NULL pointer at the end of the array if not all 100 slots are used
    if (t < 100) {
        tab[t] = NULL;
    }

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

///////////////////////////////////////////////////////////////:


// char *receive_data(int sockfd)
// {
//     char *buffer = malloc(1024);
//     if (!buffer) {
//         perror("Failed to allocate buffer");
//         return NULL;
//     }

//     int bytes_received = recv(sockfd, buffer, 1024 - 1, 0);
//     if (bytes_received <= 0) {
//         free(buffer);
//         return NULL;
//     }

//     buffer[bytes_received] = '\0'; // Ensure null termination
//     return buffer;
// }


// int count_elements(const char *str) {
//     int count = 1;
//     while (*str) {
//         if (*str == ':' || *str == '\n') count++;
//         str++;
//     }
//     return count;
// }


// char **split_data(const char *data)
// {
//     int n = count_elements(data);
//     char **result = malloc(sizeof(char *) * (n + 1));
//     if (!result) return NULL;

//     int i = 0;
//     const char *start = data;
//     while (*data) {
//         if (*data == ':' || *data == '\n' || *data == '\0') {
//             int len = data - start;
//             result[i] = malloc(len + 1);
//             if (result[i]) {
//                 strncpy(result[i], start, len);
//                 result[i][len] = '\0';
//             }
//             i++;
//             start = data + 1;
//         }
//         if (*data == '\0') break;
//         data++;
//     }

//     result[i] = NULL; // Null terminate the array
//     return result;
// }


// char **receive_from_server(int sockfd)
// {
//     char *raw_data = receive_data(sockfd);
//     if (!raw_data) return NULL;

//     char **parsed_data = split_data(raw_data);
//     free(raw_data);
//     return parsed_data;
// }
