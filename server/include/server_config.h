/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** server_config
*/

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include "../../libs/myteams/logging_server.h"

#define MAX_CLIENTS 300
#define BUFFER_SIZE 1024
#define MAX_NAME_LENGTH 32
#define MAX_DESCRIPTION_LENGTH 255
#define MAX_BODY_LENGTH 512
#define UUID_STR_LEN 37

struct s_message;
struct s_user;
struct s_team;
struct s_channel;
struct s_thread;

typedef struct s_message {
    char uuid[UUID_STR_LEN];
    char user_uuid[UUID_STR_LEN];
    char body[MAX_BODY_LENGTH];
    struct s_message *next;
} message_t;

typedef struct s_thread {
    char uuid[UUID_STR_LEN];
    char title[MAX_NAME_LENGTH];
    char body[MAX_BODY_LENGTH];
    char user_uuid[UUID_STR_LEN];
    message_t *replies;
    struct s_thread *next;
} thread_t;

typedef struct s_channel {
    char uuid[UUID_STR_LEN];
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    thread_t *threads;
    struct s_channel *next;
} channel_t;

typedef struct s_team {
    char uuid[UUID_STR_LEN];
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    struct s_user *members;
    channel_t *channels;
    struct s_team *next;
} team_t;

typedef struct s_user {
    int socket;
    char uuid[UUID_STR_LEN];
    char name[MAX_NAME_LENGTH];
    bool is_logged_in;
    team_t *subscribed_teams;
    message_t *private_message;
    struct s_user *next;
} user_t;

typedef struct server_s {
    int sockfd;
    struct sockaddr_in serv_addr;
    fd_set readfds;
    int max_fd;
    user_t *users;
    team_t *teams;
} server_t;

// Function prototypes for server operations
int my_server_loop(server_t *server);
server_t *init_server(int port);
void update_max_fd(server_t *server);
void accept_new_client(server_t *server);
/// call server_event_user_logged_in
void handle_client_activity(server_t *server, int i);
void close_server(server_t *server);

user_t *import_user(server_t *server);
/// call server_event_user_loaded
team_t *import_team(server_t *server);

// Function prototypes for handling users
bool *create_user(server_t *server, const char *name, int socket); ////
/// call server_event_user_created
user_t *get_user_by_uuid(server_t *server, const char *user_uuid); ////
user_t *get_user_by_name(server_t *server, const char *name); ////
team_t *subscribe_user_to_team(user_t *user, team_t *team); ////
/// call server_event_user_subscribed
bool unsubscribe_user_from_team(user_t *user, team_t *team); ////
/// call server_event_user_unsubscribed
void delete_user(server_t *server, const char *user_uuid); ////
/// call server_event_user_logged_out
message_t *send_private_message(user_t *sender, user_t *receiver
    , const char *body);
/// call server_event_private_message_sended
message_t *get_private_message_by_uuid(user_t *user
    , const char *message_uuid); ////


// Function prototypes for handling teams, channels, threads, and messages
team_t *create_team(server_t *server, const char *name, const char *description
    , const char *creator_uuid);
/// call server_event_team_created
channel_t *create_channel(team_t *team, const char *name
    , const char *description);
/// call server_event_channel_created
thread_t *create_thread(channel_t *channel, const char *title, const char *body
    , const char *creator_uuid);
/// call server_event_thread_created
message_t *create_reply(thread_t *thread, const char *body
    , const char *creator_uuid);
/// call server_event_reply_created

void generate_uuid(char *uuid_str);

// Function prototypes for loading and saving server state
int save_server_state(const server_t *server);
int load_server_state(server_t *server);
