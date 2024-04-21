/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_messages
*/

#include "../../include/server_config.h"

int handle_messages(server_t *server, user_t *user, char **args)
{
    message_t *get_messages = user->private_message;
    user_t *user_to_send = find_user_by_uuid(server, args[1]);
    char buffer[1024];

    if (!user_to_send) {
        snprintf(buffer, sizeof(buffer), "error_unknown_user;%s\n", args[1]);
        send(user->socket, buffer, strlen(buffer), 0);
        return -1;
    }
    while (get_messages != NULL) {
        if (strncmp(get_messages->uuid, args[1], 37) == 0) {
            snprintf(buffer, sizeof(buffer), "%s;%s;%s\n",
                get_messages->user_uuid, convert_time_to_string
                    (get_messages->timestamp), get_messages->body);
            send_formatted_output(user->socket, buffer);
        }
        get_messages = get_messages->next;
    }
    return 0;
}
