/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** command_dispatcher
*/

#include "../include/client_functions.h"

// Define the command array
Command commands[] = {
    {"/create", handle_create},
    {"/login", handle_login},
    {"/logout", handle_logout},
    {"/list", handle_list},
    {"/info", handle_info},
    {NULL, NULL}  // Sentinel to mark the end of the array
};

void handle_command(int sockfd, char *buffer, fd_set read_fds)
{
    char *command = strtok(buffer, " ");
    for (int i = 0; commands[i].command != NULL; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            commands[i].handler(sockfd, buffer, read_fds);
            return;
        }
    }
    handle_other_commands(sockfd, buffer, command, read_fds);
}
