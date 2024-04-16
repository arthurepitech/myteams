/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main
*/

#include "../include/server_config.h"

int main(int ac, char **av)
{
    int port = atoi(av[1]);
    server_t *server = init_server(port);

    if (ac != 2) {
        printf("Usage: ./myteams_server [port]\n");
        return 84;
    }
    if (server == NULL)
        return 84;
    while (1) {
        if (my_server_loop(server) != 0)
            break;
    }
    close_server(server);
    return 0;
}
