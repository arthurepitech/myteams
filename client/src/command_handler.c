/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** command_handler
*/

#include "../include/client_info.h"

command_handler_t command_table[] = {
    {"/login", handle_login},
    {"/logout", handle_logout},
    // {"/create", handle_create},
    // {"/list", handle_list},
    // {"/info", handle_info},
    {NULL, NULL}  // Sentinel to mark the end of the array
};

void command_handler(client_t *client)
{
    client->buffer = strtok(client->buffer, "\n");
    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strncmp(client->buffer, command_table[i].command
            , strlen(command_table[i].command)) == 0) {
            command_table[i].handler(client);
            return;
        }
    }
}
