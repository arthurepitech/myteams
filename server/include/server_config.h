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

#define MAX_WORDS 3
#define MAX_LENGTH 1024

#define CUR_REP user->current_team->channels->threads->replies
#define CUR_TH user->current_team->channels->threads
#define CUR_CH user->current_team->channels
#define CUR_TE user->current_team

struct s_message;
struct s_user;
struct s_team;
struct s_channel;
struct s_thread;

typedef struct s_message {
    const char *uuid;
    const char *user_uuid;
    const char *body;
    time_t timestamp;
    struct s_message *next;
} message_t;

typedef struct s_thread {
    const char *uuid;
    const char *title;
    const char *body;
    char *user_uuid;
    time_t timestamp;
    message_t *replies;
    struct s_thread *next;
} thread_t;

typedef struct s_channel {
    const char *uuid;
    const char *name;
    const char *description;
    thread_t *threads;
    struct s_channel *next;
} channel_t;

typedef struct s_team {
    const char *uuid;
    const char *name;
    const char *description;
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
    const char *uuid;
    const char *name;
    bool is_logged_in;
    bool is_connected;
    message_t *private_message;
    struct s_user *next;
    // Context tracking
    context_level_t context_level;
    team_t *current_team;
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
char **split_input(char *input);
int get_nb_words(char *input);
char **my_str_to_word_array(char *input);
int dispatch_command(server_t *server, user_t *user, char *input);

void send_formatted_output(int socket, char *output);

char *generate_uuid_string(void);
void update_use_team(server_t *server, user_t *user);
void remove_user_from_list(server_t *server, user_t *user);
// SUBSCRIPTION MANAGEMENT
int subscribe_user_to_team(server_t *server
    , user_t *user, const char *team_uuid);
/// call server_event_user_subscribed
int unsubscribe_user_from_team(server_t *server
    , user_t *user, const char *team_uuid);
/// call server_event_user_unsubscribed
int is_user_subscribed_to_team(server_t *server, user_t *user
    , const char *team_uuid);

message_t *send_private_message(user_t *sender, user_t *receiver
    , const char *body);
/// call server_event_private_message_sended


// Function prototypes for creating entities
void create_team(server_t *server, user_t *user, char **args);
void create_channel(server_t *server, user_t *user, char **args);

void create_thread(server_t *server, user_t *user, char **args);
void create_reply(server_t *server, user_t *user, char **args);


// Function prototypes for finding entities
team_t *find_team_by_uuid(server_t *server, const char *team_uuid);
channel_t *find_channel_by_uuid(server_t *server, const char *channel_uuid);
thread_t *find_thread_by_uuid(server_t *server, const char *thread_uuid);
message_t *find_message_by_uuid(server_t *server, const char *message_uuid);
user_t *find_user_by_uuid(server_t *server, const char *user_uuid);
channel_t *find_channel_in_team_by_uuid(team_t *team
    , const char *channel_uuid);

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

char *convert_time_to_string(time_t time);

int check_existing_team(server_t *server, const char *team_name);
int check_existing_channel(team_t *team, const char *channel_name);
int check_existing_thread(channel_t *channel, const char *thread_title);
