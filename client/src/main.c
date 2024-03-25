/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main
*/

#include "../client_config.h"
#include <stdio.h>

int main(int ac, char **av)
{
    if (ac != 3) {
        printf("Usage: ./myteams_cli [ip] [port]\n");
        return 84;
    }
    (void)av;
    return 0;
}
