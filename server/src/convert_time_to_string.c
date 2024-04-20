/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** convert_time_to_string
*/

#include "../include/server_config.h"

char *convert_time_to_string(time_t time)
{
    struct tm *tm_time = localtime(&time);
    char *buffer = malloc(20);

    if (tm_time == NULL) {
        printf("Failed to convert time to tm structure.\n");
        return NULL;
    }
    if (buffer == NULL) {
        printf("Failed to allocate memory for time string.\n");
        return NULL;
    }
    if (strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", tm_time) == 0) {
        printf("Failed to format time string.\n");
        free(buffer);
        return NULL;
    }
    return buffer;
}
