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
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>
#include "../../libs/myteams/logging_server.h"
#include "../../libs/myteams/logging_client.h"

#define MAX_CLIENTS 300
#define MAX_TEAMS 100
#define MAX_CHANNELS 100
#define MAX_THREADS 100
#define MAX_MESSAGES 100
#define BUFFER_SIZE 1024

#define MAX_NAME_LENGTH 32
#define MAX_DESCRIPTION_LENGTH 255
#define MAX_BODY_LENGTH 512

struct s_message;
struct s_user;
struct s_team;
struct s_channel;
struct s_thread;

typedef struct s_message {
    char const *uuid;
    char *user_uuid;
    char body[MAX_BODY_LENGTH];
    struct s_message *next;
} message_t;

typedef struct s_thread {
    char const *uuid;
    char title[MAX_NAME_LENGTH];
    char body[MAX_BODY_LENGTH];
    char *user_uuid;
    message_t *replies;
    struct s_thread *next;
} thread_t;

typedef struct s_channel {
    char const *uuid;
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    thread_t *threads;
    struct s_channel *next;
} channel_t;

typedef struct s_team {
    char const *uuid;
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    struct s_user *members;
    channel_t *channels;
    struct s_team *next;
} team_t;

typedef enum {
    NO_CONTEXT,
    TEAM_CONTEXT,
    CHANNEL_CONTEXT,
    THREAD_CONTEXT
} context_level_t;

typedef struct s_user {
    int socket;
    char const *uuid;
    char const *name;
    bool is_logged_in;
    bool is_connected;
    team_t *subscribed_teams;
    message_t *private_message;
    struct s_user *next;
    // Context tracking
    context_level_t context_level;
    team_t *current_team;
    channel_t *current_channel;
    thread_t *current_thread;
} user_t;

typedef struct s_server {
    int sockfd;
    struct sockaddr_in serv_addr;
    fd_set readfds;
    int max_fd;
    user_t *users;
    team_t *teams;
    char **logs;
} server_t;

typedef struct s_command_entry {
    char *command;
    int (*handler)(server_t *, user_t *, char **);
} command_entry_t;

// Function prototypes for server operations
int my_server_loop(server_t *server);
server_t *init_server(int port);
char **read_file_to_array(const char *path);

void update_max_fd(server_t *server);
void accept_new_client(server_t *server);
/// call server_event_user_logged_in
void handle_client_activity(server_t *server, user_t *user);
int dispatch_command(server_t *server, user_t *user, const char *input);

char *generate_uuid_string(void);

void remove_user_from_list(server_t *server, user_t *user);
// SUBSCRIPTION MANAGEMENT
int subscribe_user_to_team(user_t *user, const char *team_uuid);
/// call server_event_user_subscribed
int unsubscribe_user_from_team(user_t *user, const char *team_uuid);
/// call server_event_user_unsubscribed

message_t *send_private_message(user_t *sender, user_t *receiver
    , const char *body);
/// call server_event_private_message_sended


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
void delete_message(thread_t *thread, const char *message_uuid);


// Command handlers
int handle_help(server_t *server, user_t *user, char **args);
int handle_login(server_t *server, user_t *user, char **args);
int handle_logout(server_t *server, user_t *user, char **args);
int handle_users(server_t *server, user_t *user, char **args);
int handle_user(server_t *server, user_t *user, char **args);
int handle_send(server_t *server, user_t *user, char **args);
int handle_messages(server_t *server, user_t *user, char **args);
int handle_subscribe(server_t *server, user_t *user, char **args);
int handle_subscribed(server_t *server, user_t *user, char **args);
int handle_unsubscribe(server_t *server, user_t *user, char **args);
int handle_use(server_t *server, user_t *user, char **args);
int handle_create(server_t *server, user_t *user, char **args);
int handle_list(server_t *server, user_t *user, char **args);
int handle_info(server_t *server, user_t *user, char **args);

// Function for close
void close_server(server_t *server);
void close_teams(team_t *team);
void close_channels(channel_t *channel);
void close_threads(thread_t *thread);
void close_messages(message_t *message);
void close_users(user_t *users);
void close_user(user_t *user);

// Server state persistence
int save_server_state(const server_t *server);
int load_server_state(server_t *server);
