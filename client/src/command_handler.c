/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** command_handler
*/

#include "../include/client_info.h"

char *clear_buffer(char *buffer)
{
    for (long unsigned i = 0; i < strlen(buffer); i++) {
        buffer[i] = '\0';
    }
    return buffer;
}

command_handler_t command_table[] = {
    {"/login", handle_login},
    {"/logout", handle_logout},
    {"/help", handle_help},
    {"/create", handle_create},
    {"/list", handle_list},
    {"/info", handle_info},
    {"/users", handle_users},
    {"/user", handle_user},
    {"/send", handle_send},
    {"/messages", handle_messages},
    {"/subscribed", handle_subscribed},
    {"/subscribe", handle_subscribe},
    {"/unsubscribe", handle_unsubscribe},
    {"/use", handle_use},
    {NULL, NULL}  // Sentinel to mark the end of the array
};

void clear_socket(int sockfd)
{
    for (int i = 0; i < 1024; i++)
        recv(sockfd, NULL, 0, 0);
}

void command_handler(client_t *client)
{
    char *command = strdup(client->buffer);
    command = strtok(command, " \n");

    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strcmp(command, command_table[i].command) == 0
            && client->is_logged == false && i > 2) {
            send_formatted_output(client->sockfd, "error_unauthorized\n");
            return;
        }
        if (strcmp(command, command_table[i].command) == 0) {
            command_table[i].handler(client);
            return;
        }
    }
}
