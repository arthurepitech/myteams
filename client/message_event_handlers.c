#include "include/client_functions.h"

void server_event_message_list(int sockfd) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Message List Requested");
    send_to_server(sockfd, buffer);
}

void server_event_message_sent(int sockfd, const char* user_uuid, const char* message) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Message Sent: User UUID=%s, Message=%s", user_uuid, message);
    send_to_server(sockfd, buffer);
}

void server_event_user_info(int sockfd, const char* username) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "User Info Requested: Username=%s", username);
    send_to_server(sockfd, buffer);
}

void server_event_help(int sockfd) {
    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "Help Requested");
    send_to_server(sockfd, buffer);
}
