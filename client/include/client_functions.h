// client_functions.h

#ifndef CLIENT_FUNCTIONS_H
#define CLIENT_FUNCTIONS_H

#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../../libs/myteams/logging_client.h"


#define BUFFER_SIZE 1024

typedef void (*CommandHandler)(int sockfd, char *buffer, fd_set readfds);

typedef struct {
    char *command;
    CommandHandler handler;
} Command;

typedef struct {
    const char* channel_uuid;
    const char* thread_uuid;
    const char* user_uuid;
    const char* thread_title;
    const char* thread_body;
} ThreadInfo;

extern Command commands[];

// Function Declarations
void handle_create(int sockfd, char * buffer, fd_set readfds);
void handle_login(int sockfd, char * buffer, fd_set readfds);
void handle_logout(int sockfd, char * buffer, fd_set readfds);
void handle_list(int sockfd, char * buffer, fd_set readfds);
void handle_info(int sockfd, char * buffer, fd_set readfds);
void handle_other_commands(int sockfd, char * buffer, char *command, fd_set readfds);
void send_to_server(int sockfd, const char *message);
void receive_from_server(int sockfd, char ***response);
int setup_connection();
void handle_command(int sockfd, char *buffer, fd_set read_fds);

#endif
