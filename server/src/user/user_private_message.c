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
    char uuid_str[UUID_STR_LEN];

    if (!sender || !receiver || !body)
        return NULL;
    if (!new_message) {
        perror("Allocation error for new message");
        return NULL;
    }
    generate_uuid(uuid_str);
    strncpy(new_message->uuid, uuid_str, UUID_STR_LEN);
    strncpy(new_message->user_uuid, sender->uuid, UUID_STR_LEN);
    strncpy(new_message->body, body, MAX_BODY_LENGTH);
    new_message->next = receiver->private_message;
    receiver->private_message = new_message;
    server_event_private_message_sended(sender->uuid, receiver->uuid, body);
    return new_message;
}

message_t *get_private_message_by_uuid(user_t *user, const char *message_uuid)
{
    message_t *current_message = user->private_message;

    if (!user || !message_uuid)
        return NULL;
    while (current_message != NULL) {
        if (strcmp(current_message->uuid, message_uuid) == 0) {
            return current_message;
        }
        current_message = current_message->next;
    }
    return NULL;
}
