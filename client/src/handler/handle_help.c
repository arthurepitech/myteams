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
        "\t/help - Displays help.\n"
        "\t/login [username] - Logs in with username.\n"
        "\t/logout - Logs out current user.\n"
        "\t/users - Lists all users.\n"
        "\t/user [user_uuid] - Shows user info by ID.\n"
        "\t/send [user_uuid] [message] - Sends message to user.\n"
        "\t/messages [user_uuid] - Lists messages with user.\n"
        "\t/subscribe [team_uuid] - Subscribes to team notifications.\n"
        "\t/subscribed [?team_uuid] - Lists subscriptions.\n"
        "\t/unsubscribe [team_uuid] - Ends subscriptions.\n"
        "\t/use [?team_uuid] [?channel_uuid] [?thread_uuid] - Sets context.\n"
        "\t/create - Creates based on context.\n"
        "\t/list - Lists entities based on context.\n"
        "\t/info - Displays details based on context.\n";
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
    send_formatted_output(client->sockfd, get_help_text());
}
