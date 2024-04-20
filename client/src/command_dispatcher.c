/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** command_dispatcher
*/

#include "../include/client_functions.h"

// Define the command array
command_handler_t command_table[] = {
    {"/login", handle_login},
    {"/logout", handle_logout},
    // {"/create", handle_create},
    // {"/list", handle_list},
    // {"/info", handle_info},
    {NULL, NULL}  // Sentinel to mark the end of the array
};

void handle_command(int sockfd, char *buffer, fd_set read_fds)
{
    char *command = strtok(buffer, "\n");

    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strncmp(command, command_table[i].command
            , strlen(command_table[i].command)) == 0) {
            command_table[i].handler(sockfd, command, read_fds);
            return;
        }
    }
    // handle_other_commands(sockfd, buffer, command, read_fds);
}
