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

    if (!user_to_send) {
        dprintf(user->socket, "error_unknown_user\n");
        return -1;
    }
    while (get_messages != NULL) {
        if (strncmp(get_messages->uuid, args[1], 37) == 0)
            dprintf(user->socket, "%s:%ld:%s\n", get_messages->user_uuid,
                get_messages->timestamp, get_messages->body);
        get_messages = get_messages->next;
    }
    return 0;
}
