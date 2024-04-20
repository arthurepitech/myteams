/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main
*/

#include "../include/client_info.h"

int main(int argc, char **argv)
{
    client_t client;

    if (argc != 3 || (argc == 2 && strcmp(argv[1], "-help") == 0)) {
        printf("Usage: %s <ip> <port>\n", argv[0]);
        return argc == 2 ? 0 : 84;
    }
    client.buffer_size = 1024;
    if (!initialize_client(&client, argv[1], atoi(argv[2])))
        main_loop(&client);
    cleanup_client(&client);
    return 0;
}
