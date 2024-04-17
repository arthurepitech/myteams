/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** handle_use
*/

#include "../../include/server_config.h"

int short_use(server_t *server, user_t *user, char **args)
{
    channel_t *channel;
    thread_t *thread;

    channel = find_channel_by_uuid(server, args[1]);
    if (channel) {
        user->context_level = CHANNEL_CONTEXT;
        user->current_channel = channel;
        user->current_thread = NULL;
        return 1;
    }
    thread = find_thread_by_uuid(server, args[1]);
    if (thread) {
        user->context_level = THREAD_CONTEXT;
        user->current_thread = thread;
        return 1;
    }
    write(user->socket, "Invalid UUID\n", 13);
    user->context_level = NO_CONTEXT;
    return 0;
}

int handle_use(server_t *server, user_t *user, char **args)
{
    team_t *team;

    team = find_team_by_uuid(server, args[1]);
    if (team) {
        if (is_user_subscribed_to_team(user, args[1])) {
            user->context_level = TEAM_CONTEXT;
            user->current_team = team;
            user->current_channel = NULL;
            user->current_thread = NULL;
            return 1;
        } else {
            write(user->socket, "You are not subscribed to this team\n", 36);
            return -1;
        }
    }
    return short_use(server, user, args);
}
