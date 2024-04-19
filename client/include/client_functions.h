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

#define BUFFER_SIZE 1024

typedef void (*CommandHandler)(int sockfd, char *buffer);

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
void handle_create(int sockfd, char *buffer);
void handle_login(int sockfd, char *buffer);
void handle_logout(int sockfd, char *buffer);
void handle_list(int sockfd, char *buffer);
void handle_info(int sockfd, char *buffer);
void handle_other_commands(int sockfd, char *buffer, char *command);
void send_to_server(int sockfd, const char *message);
void receive_from_server(int sockfd);
int setup_connection(int port);
void handle_command(int sockfd, char *buffer);

// Event Functions Declarations
void server_event_team_created(int sockfd, const char* team_uuid, const char* team_name, const char* user_uuid);
void server_event_channel_created(int sockfd, const char* team_uuid, const char* channel_uuid, const char* channel_name);
void server_event_thread_created(int sockfd, const ThreadInfo* info);
void format_thread_creation_message(char* buffer, size_t buffer_size, const ThreadInfo* info);
void server_event_reply_created(int sockfd, const char* thread_uuid, const char* user_uuid, const char* reply_body);
void server_event_logged_in(int sockfd, const char* user_uuid, const char* username);
void server_event_logged_out(int sockfd, const char* user_uuid);
void server_event_team_list(int sockfd, const char* user_uuid);
void server_event_channel_list(int sockfd, const char* team_uuid);
void server_event_thread_list(int sockfd, const char* channel_uuid);
void server_event_reply_list(int sockfd, const char* thread_uuid);
void server_event_team_info(int sockfd, const char* team_uuid);
void server_event_channel_info(int sockfd, const char* channel_uuid);
void server_event_thread_info(int sockfd, const char* thread_uuid);
void server_event_reply_info(int sockfd, const char* reply_uuid);
void server_event_user_list(int sockfd);
void server_event_message_list(int sockfd);
void server_event_message_sent(int sockfd, const char* user_uuid, const char* message);
void server_event_user_info(int sockfd, const char* username);
void server_event_help(int sockfd);
char *generate_uuid();

#endif
