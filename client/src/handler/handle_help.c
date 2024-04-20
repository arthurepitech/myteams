/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_login
*/

#include "../../include/client_info.h"

char *get_help_text(void)
{
    return
        "Available commands:\n"
        "/help - Displays help.\n"
        "/login [username] - Logs in with username.\n"
        "/logout - Logs out current user.\n"
        "/users - Lists all users.\n"
        "/user [user_uuid] - Shows user info by ID.\n"
        "/send [user_uuid] [message] - Sends message to user.\n"
        "/messages [user_uuid] - Lists messages with user.\n"
        "/subscribe [team_uuid] - Subscribes to team notifications.\n"
        "/subscribed [?team_uuid] - Lists subscriptions.\n"
        "/unsubscribe [team_uuid] - Ends subscriptions.\n"
        "/use [?team_uuid] [?channel_uuid] [?thread_uuid] - Sets context.\n"
        "/create - Creates based on context.\n"
        "/list - Lists entities based on context.\n"
        "/info - Displays details based on context.\n";
}

void handle_help(client_t *client)
{
    char **response = NULL;

    if (client->is_logged == false) {
        client_error_unauthorized();
        return;
    }
    send_to_server(client->sockfd, client->buffer);
    response = receive_from_server(client->sockfd);
    dprintf(client->sockfd, "%s\n", get_help_text());
}
