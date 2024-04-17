#include "include/client_functions.h"

void server_event_team_info(int sockfd, const char* team_uuid) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Team Info Requested: UUID=%s", team_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_channel_info(int sockfd, const char* channel_uuid) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Channel Info Requested: UUID=%s", channel_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_thread_info(int sockfd, const char* thread_uuid) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Thread Info Requested: UUID=%s", thread_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_reply_info(int sockfd, const char* reply_uuid) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Reply Info Requested: UUID=%s", reply_uuid);
    send_to_server(sockfd, buffer);
}

void server_event_user_list(int sockfd) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "User List Requested");
    send_to_server(sockfd, buffer);
}
