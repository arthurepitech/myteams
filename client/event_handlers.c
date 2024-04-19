#include "include/client_functions.h"

void server_event_team_created(int sockfd, const char* team_uuid, const char* team_name, const char* user_uuid)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Team Created: UUID=%s, Name=%s, User=%s", team_uuid, team_name, user_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_channel_created(int sockfd, const char* team_uuid, const char* channel_uuid, const char* channel_name)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Channel Created: Team UUID=%s, Channel UUID=%s, Name=%s", team_uuid, channel_uuid, channel_name);
    send_to_server(sockfd, buffer);
}

void server_event_thread_created(int sockfd, const ThreadInfo* info)
{
    char buffer[1024];
    format_thread_creation_message(buffer, sizeof(buffer), info);
    send_to_server(sockfd, buffer);
}

void server_event_reply_created(int sockfd, const char* thread_uuid, const char* user_uuid, const char* reply_body)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Reply Created: Thread UUID=%s, User UUID=%s, Body=%s", thread_uuid, user_uuid, reply_body);
    send_to_server(sockfd, buffer);
}

void server_event_logged_in(int sockfd, const char* user_uuid, const char* username)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "User Logged In: UUID=%s, Username=%s", user_uuid, username);
    send_to_server(sockfd, buffer);
}
