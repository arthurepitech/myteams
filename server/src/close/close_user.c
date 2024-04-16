/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** close_user
*/

#include "../../include/server_config.h"

// Close and free all user subscriptions, private messages
void close_user(user_t *user)
{
    if (user->private_message)
        close_messages(user->private_message);
    if (user->subscribed_teams)
        close_teams(user->subscribed_teams);
    close(user->socket);
    memset(user, 0, sizeof(user_t));
    free(user);
}

// Close and free all users
void close_users(user_t *users)
{
    user_t *current = users;
    user_t *next = NULL;

    while (current) {
        next = current->next;
        close_user(current);
        free(current);
        current = next;
    }
}
