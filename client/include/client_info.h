/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** client_info
*/

#pragma once

#include "../../libs/myteams/logging_client.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <stdbool.h>

typedef enum {
    NO_CONTEXT,
    TEAM_CONTEXT,
    CHANNEL_CONTEXT,
    THREAD_CONTEXT
} context_level_t;

typedef struct s_client {
    bool is_logged;
    int sockfd;
    struct sockaddr_in server_addr;
    char *buffer;
    size_t buffer_size;
    fd_set read_fds;
    context_level_t context_level;
} client_t;

typedef struct s_command_handler {
    char *command;
    void (*handler)(client_t *);
} command_handler_t;

client_t *initialize_client(char *ip, int port);
int setup_connection(void);
void main_loop(client_t *client);
void cleanup_client(client_t *client);
void command_handler(client_t *client);

void send_to_server(int sockfd, const char *message);
char **receive_from_server(int sockfd);

void handle_login(client_t *client);
void handle_logout(client_t *client);
void handle_create(client_t *client);
void handle_list(client_t *client);
void handle_info(client_t *client);
void handle_messages(client_t *client);
void handle_send(client_t *client);
void handle_subscribe(client_t *client);
void handle_subscribed(client_t *client);
void handle_unsubscribe(client_t *client);
void handle_use(client_t *client);
void handle_users(client_t *client);
void handle_user(client_t *client);
void handle_help(client_t *client);

time_t convert_string_to_time(const char *time_string);
void send_formatted_output(int socket, char *output);
