/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_help
*/

#include "../../include/server_config.h"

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

int handle_help(server_t *server, user_t *user, char **args)
{
    ssize_t bytes_sent;

    bytes_sent = send(user->socket, get_help_text()
        , strlen(get_help_text()), 0);
    if (bytes_sent < 0) {
        perror("Failed to send help text");
        return -1;
    }
    return 0;
}
