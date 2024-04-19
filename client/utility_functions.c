#include "include/client_functions.h"
#include <uuid/uuid.h>

void send_to_server(int sockfd, const char *message)
{
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Failed to send message to server");
    }
}

void handle_other_commands(int sockfd, char *buffer, char *command)
{
    char *message;
    char *username;

    if (strcmp(command, "/users") == 0) {
        server_event_user_list(sockfd);
    } else if (strcmp(command, "/messages") == 0) {
        server_event_message_list(sockfd);
    } else if (strcmp(command, "/send") == 0) {
        message = strtok(NULL, " ");
        server_event_message_sent(sockfd, "user_uuid", message);
    } else if (strcmp(command, "/user") == 0) {
        username = strtok(NULL, " ");
        server_event_user_info(sockfd, username);
    } else if (strcmp(command, "/help") == 0) {
        server_event_help(sockfd);
    } else {
        printf("Unknown command\n");
    }
}

void format_thread_creation_message(char* buffer, size_t buffer_size, const ThreadInfo* info)
{
    snprintf(buffer, buffer_size, "Thread Created: Channel UUID=%s, Thread UUID=%s, User=%s, Title=%s, Body=%s",
             info->channel_uuid, info->thread_uuid, info->user_uuid, info->thread_title, info->thread_body);
}

char *generate_uuid()
{
    char uuid_str[37];
    uuid_t binuuid;
    uuid_generate_random(binuuid);
    uuid_unparse_lower(binuuid, uuid_str);
    return uuid_str;
}
