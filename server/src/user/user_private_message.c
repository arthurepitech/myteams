/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** user_private_message.c
*/

#include "../../include/server_config.h"

message_t *send_private_message(user_t *sender, user_t *receiver
    , const char *body)
{
    message_t *new_message = malloc(sizeof(message_t));

    if (!sender || !new_message || !body)
        return NULL;
    if (!receiver) {
        printf("error_unknown_user\n");
        return NULL;
    }
    new_message->uuid = generate_uuid_string();
    new_message->user_uuid = sender->uuid;
    new_message->body = strdup(body);
    new_message->next = receiver->private_message;
    new_message->timestamp = time(NULL);
    receiver->private_message = new_message;
    server_event_private_message_sended(sender->uuid, receiver->uuid, body);
    dprintf(receiver->socket, "%s:%s\n", receiver->uuid, body);
    return new_message;
}
