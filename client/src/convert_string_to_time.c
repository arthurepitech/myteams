/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** convert_string_to_time
*/

#include "../include/client_info.h"
#include <time.h>
#include <stdio.h>

time_t convert_string_to_time(const char *time_string)
{
    struct tm tm = {0};

    strptime(time_string, "%Y-%m-%d %H:%M:%S", &tm);
    return mktime(&tm);
}
