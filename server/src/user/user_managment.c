/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** user_managment
*/

#include "../../include/server_config.h"

bool create_user(server_t *server, const char *name, int socket)
{
    char uuid_str[UUID_STR_LEN];
    user_t *new_user = malloc(sizeof(user_t));

    generate_uuid(uuid_str);
    if (!new_user) {
        perror("Allocation error");
        return false;
    }
    strncpy(new_user->uuid, uuid_str, UUID_STR_LEN);
    strncpy(new_user->name, name, MAX_NAME_LENGTH);
    new_user->socket = socket;
    new_user->is_logged_in = false;
    new_user->subscribed_teams = NULL;
    new_user->private_message = NULL;
    new_user->next = server->users;
    server->users = new_user;
    server_event_user_created(new_user->uuid, new_user->name);
    return true;
}

user_t *get_user_by_uuid(server_t *server, const char *user_uuid)
{
    user_t *current = server->users;

    while (current != NULL) {
        if (strcmp(current->uuid, user_uuid) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

user_t *get_user_by_name(server_t *server, const char *name)
{
    user_t *current = server->users;

    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void delete_user(server_t *server, const char *user_uuid)
{
    user_t **curr = &server->users;
    user_t *temp;

    while (*curr != NULL) {
        if (strcmp((*curr)->uuid, user_uuid) == 0) {
            temp = *curr;
            *curr = (*curr)->next;
            free(temp);
            server_event_user_logged_out(user_uuid);
            return;
        }
        curr = &(*curr)->next;
    }
}
