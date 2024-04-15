/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** main
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "../client_config.h"

#define BUFFER_SIZE 1024

int sockfd;
char current_team_uuid[37] = "";
char current_channel_uuid[37] = "";
char current_thread_uuid[37] = "";

void init_connection(const char* ip, int port) {
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection Failed");
        exit(EXIT_FAILURE);
    }
    printf("Connected to the server at %s:%d\n", ip, port);
}

void close_connection() {
    close(sockfd);
    printf("Connection closed\n");
}

void send_command(const char* cmd) {
    send(sockfd, cmd, strlen(cmd), 0);
}

void receive_response() {
    char buffer[BUFFER_SIZE];
    int bytes_read = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (bytes_read > 0) {
        buffer[bytes_read] = '\0';
        printf("%s\n", buffer);
    } else if (bytes_read == 0) {
        printf("Server closed the connection\n");
        exit(EXIT_SUCCESS);
    } else {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
}

void handle_command(const char* input) {
    char command[BUFFER_SIZE] = {0};
    if (strncmp(input, "/login", 6) == 0) {
        snprintf(command, BUFFER_SIZE, "LOGIN %s", input + 7);
    } else if (strcmp(input, "/logout") == 0) {
        snprintf(command, BUFFER_SIZE, "LOGOUT");
    } else if (strcmp(input, "/users") == 0) {
        snprintf(command, BUFFER_SIZE, "USERS");
    } else if (strncmp(input, "/user ", 6) == 0) {
        snprintf(command, BUFFER_SIZE, "USER %s", input + 6);
    } else if (strncmp(input, "/send ", 6) == 0) {
        char* second_part = strchr(input + 6, ' ');
        if (second_part != NULL) {
            *second_part = '\0'; // separate UUID from message
            snprintf(command, BUFFER_SIZE, "SEND %s %s", input + 6, second_part + 1);
        }
    } else if (strncmp(input, "/messages ", 10) == 0) {
        snprintf(command, BUFFER_SIZE, "MESSAGES %s", input + 10);
    } else if (strncmp(input, "/subscribe ", 11) == 0) {
        snprintf(command, BUFFER_SIZE, "SUBSCRIBE %s", input + 11);
    } else if (strncmp(input, "/unsubscribe ", 13) == 0) {
        snprintf(command, BUFFER_SIZE, "UNSUBSCRIBE %s", input + 13);
    } else if (strcmp(input, "/help") == 0) {
        printf("Supported commands:\n");
        printf("/login [username]\n/logout\n/users\n/user [uuid]\n/send [uuid] [message]\n/messages [uuid]\n");
        printf("/subscribe [team_uuid]\n/unsubscribe [team_uuid]\n/help\n/quit\n");
        return;
    } else {
        printf("Unknown command. Type /help for a list of commands.\n");
        return;
    }

    send_command(command);
    receive_response();
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <IP> <port>\n", argv[0]);
        return 1;
    }
    const char* server_ip = argv[1];
    int server_port = atoi(argv[2]);

    init_connection(server_ip, server_port);

    printf("Enter '/quit' to exit\n");
    char input[BUFFER_SIZE];
    while (1) {
        printf("myteams_cli> ");
        fgets(input, BUFFER_SIZE, stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline char
        if (strcmp(input, "/quit") == 0) break;
        handle_command(input);
    }

    close_connection();
    return 0;
}
