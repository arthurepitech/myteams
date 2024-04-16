/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** close_server
*/

#include "../../include/server_config.h"

// Close and free a message list
void close_messages(message_t *message)
{
    message_t *current = message;
    message_t *next = NULL;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
}

// Close and free threads, including their messages
void close_threads(thread_t *thread)
{
    thread_t *current = thread;
    thread_t *next = NULL;

    while (current) {
        next = current->next;
        close_messages(current->replies);
        free(current);
        current = next;
    }
}

// Close and free channels, including their threads
void close_channels(channel_t *channel)
{
    channel_t *current = channel;
    channel_t *next = NULL;

    while (current) {
        next = current->next;
        close_threads(current->threads);
        free(current);
        current = next;
    }
}

// Close and free teams, including their channels
void close_teams(team_t *team)
{
    team_t *current = team;
    team_t *next = NULL;

    while (current) {
        next = current->next;
        close_channels(current->channels);
        free(current);
        current = next;
    }
}

void close_server(server_t *server)
{
    if (server->teams)
        close_teams(server->teams);
    if (server->users)
        close_users(server->users);
    close(server->sockfd);
    for (int i = 0; server->logs[i]; i++)
        free(server->logs[i]);
    free(server);
}
