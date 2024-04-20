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
    {"/subscribe", handle_subscribe},
    {"/subscribed", handle_subscribed},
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
    client->buffer = strtok(client->buffer, "\n");
    for (int i = 0; command_table[i].command != NULL; i++) {
        if (strncmp(client->buffer, command_table[i].command
            , strlen(command_table[i].command)) == 0
            && client->is_logged == false && i > 2) {
            client->buffer = clear_buffer(client->buffer);
            // clear_socket(client->sockfd);
            client_error_unauthorized();
            return;
        }
        if (strncmp(client->buffer, command_table[i].command
            , strlen(command_table[i].command)) == 0) {
            command_table[i].handler(client);
            client->buffer = clear_buffer(client->buffer);
            // clear_socket(client->sockfd);
            return;
        }
    }
}
