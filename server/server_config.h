/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** server_config
*/

#pragma once

#define MAX_CLIENTS 300
#define BUFFER_SIZE 1024
#define MAX_NAME_LENGTH 32
#define MAX_DESCRIPTION_LENGTH 255
#define MAX_BODY_LENGTH 512
#define UUID_STR_LEN 37

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>

typedef struct s_user {
    char user_uuid[UUID_STR_LEN];
    char user_name[MAX_NAME_LENGTH];
    bool is_logged;
} user_t;

typedef struct s_team {
    char team_uuid[UUID_STR_LEN];
    char team_name[MAX_NAME_LENGTH];
    char team_description[MAX_DESCRIPTION_LENGTH];
    user_t *team_members;
    channel_t *team_channels;
} team_t;

typedef struct s_channel {
    char channel_uuid[UUID_STR_LEN];
    char channel_name[MAX_NAME_LENGTH];
    char channel_description[MAX_DESCRIPTION_LENGTH];
    thread_t *channel_threads;
} channel_t;

typedef struct s_thread {
    char thread_uuid[UUID_STR_LEN];
    char thread_title[MAX_NAME_LENGTH];
    char thread_body[MAX_BODY_LENGTH];
    char user_uuid[UUID_STR_LEN];
    message_t *thread_comments;
} thread_t;

typedef struct s_message {
    char message_uuid[UUID_STR_LEN];
    char user_uuid[UUID_STR_LEN];
    char message_body[MAX_BODY_LENGTH];
} message_t;

typedef struct server_s {
    int sockfd;
    int client_sockets[MAX_CLIENTS];
    struct sockaddr_in serv_addr;
    fd_set readfds;
    int max_fd;
    user_t *users;
    team_t *teams;
} server_t;

int my_server_loop(server_t *server);
server_t *init_server(int port);
void update_max_fd(server_t *server);
void accept_new_client(server_t *server);
void handle_client_activity(server_t *server, int i);
void close_server(server_t *server);
