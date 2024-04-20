/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_use
*/

#include "../../include/server_config.h"

int short_use(server_t *server, user_t *user, char **args)
{
    channel_t *channel = user->current_team->channels;
    thread_t *thread = user->current_team->channels->threads;

    while (channel != NULL) {
        if (strncmp(channel->uuid, args[1], strlen(channel->uuid)) == 0) {
            user->context_level = CHANNEL_CONTEXT;
            dprintf(user->socket, "CHANNEL_CONTEXT");
            return 1;
        }
        channel = channel->next;
    }
    while (thread != NULL) {
        if (strncmp(thread->uuid, args[1], strlen(thread->uuid)) == 0) {
            user->context_level = THREAD_CONTEXT;
            dprintf(user->socket, "THREAD_CONTEXT");
            return 1;
        }
        thread = thread->next;
    }
    user->context_level = NO_CONTEXT;
    dprintf(user->socket, "NO_CONTEXT");
    return 0;
}

int handle_use(server_t *server, user_t *user, char **args)
{
    team_t *team;

    if (args[1] == NULL) {
        write(user->socket, "Usage: /use [UUID]", 13);
        return -1;
    }
    team = find_team_by_uuid(server, args[1]);
    if (team) {
        if (is_user_subscribed_to_team(server, user, args[1])) {
            user->context_level = TEAM_CONTEXT;
            user->current_team = team;
            dprintf(user->socket, "TEAM_CONTEXT");
            return 1;
        } else {
            write(user->socket, "You are not subscribed to this team\n", 36);
            return -1;
        }
    }
    return short_use(server, user, args);
}
