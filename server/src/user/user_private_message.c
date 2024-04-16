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
    char *uuid_str = generate_uuid_string();

    if (!sender || !receiver || !body)
        return NULL;
    if (!new_message) {
        perror("Allocation error for new message");
        return NULL;
    }
    new_message->uuid = generate_uuid_string();
    strncpy(new_message->uuid, uuid_str, strlen(uuid_str) + 1);
    strncpy(new_message->user_uuid, sender->uuid, strlen(sender->uuid) + 1);
    strncpy(new_message->body, body, MAX_BODY_LENGTH);
    new_message->next = receiver->private_message;
    receiver->private_message = new_message;
    server_event_private_message_sended(sender->uuid, receiver->uuid, body);
    return new_message;
}
