#include "include/client_functions.h"

void send_to_server(int sockfd, const char *message) {
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("Failed to send message to server");
    }
}

void handle_other_commands(int sockfd, char *buffer, char *command) {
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
