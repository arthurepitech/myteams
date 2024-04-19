#include "include/client_functions.h"

void server_event_logged_out(int sockfd, const char* user_uuid)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "User Logged Out: UUID=%s", user_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_team_list(int sockfd, const char* user_uuid)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Team List Requested: User UUID=%s", user_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_channel_list(int sockfd, const char* team_uuid)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Channel List Requested: Team UUID=%s", team_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_thread_list(int sockfd, const char* channel_uuid)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Thread List Requested: Channel UUID=%s", channel_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_reply_list(int sockfd, const char* thread_uuid)
{
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Reply List Requested: Thread UUID=%s", thread_uuid);
    send_to_server(sockfd, buffer);
}
