/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** server_config
*/

#pragma once

#define MAX_CLIENTS 300
#define MAX_TEAMS 100
#define MAX_CHANNELS 100
#define MAX_THREADS 100
#define MAX_MESSAGES 100
#define MAX_USERS 100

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

//////////// MESSAGES ////////////
// Messages info only
#define M_UUID(i) messages[i].message_uuid
#define M_USER(i) messages[i].user_uuid
#define M_BODY(i) messages[i].message_body
#define M_REP(i) messages[i].replies

struct message_t;
struct user_t;

typedef struct s_message {
    char message_uuid[UUID_STR_LEN];
    char user_uuid[UUID_STR_LEN];
    char message_body[MAX_BODY_LENGTH];
    struct message_t *replies;
} message_t;

//////////// THREADS ////////////
// Threads info only
#define TH_UUID(i) threads[i].thread_uuid
#define TH_TITLE(i) threads[i].thread_title
#define TH_BODY(i) threads[i].thread_body
#define TH_USER(i) threads[i].user_uuid
#define TH_COM(i)(j) threads[i].thread_comments[j]

typedef struct s_thread {
    char thread_uuid[UUID_STR_LEN];
    char thread_title[MAX_NAME_LENGTH];
    char thread_body[MAX_BODY_LENGTH];
    char user_uuid[UUID_STR_LEN];
    message_t *thread_comments;
} thread_t;


//////////// CHANNELS ////////////
// Channels info only
#define C_UUID(i) channels[i].channel_uuid
#define C_NAME(i) channels[i].channel_name
#define C_DESC(i) channels[i].channel_description
#define C_THR(j) channels[i].channel_threads[j]

#define TEAM_CHANNELS(i) team_channels[i]
#define TC_UUID(i) team_channels[i].channel_uuid
#define TC_NAME(i) team_channels[i].channel_name
#define TC_DESC(i) team_channels[i].channel_description
#define TC_THR(i) team_channels[i].channel_threads
#define TC_THR_R(i, j) team_channels[i].channel_threads[j]

typedef struct s_channel {
    char channel_uuid[UUID_STR_LEN];
    char channel_name[MAX_NAME_LENGTH];
    char channel_description[MAX_DESCRIPTION_LENGTH];
    thread_t *channel_threads;
} channel_t;


//////////// TEAMS ////////////
// Teams info only
#define TEAMS(i) teams[i]
#define T_UUID(i) teams[i].team_uuid
#define T_NAME(i) teams[i].team_name
#define T_DESC(i) teams[i].team_description
#define T_MEMB(i, j) teams[i].team_members[j]
#define T_CHAN(i, j) teams[i].team_channels[j]

//Team members from team
#define TEAM_MEMBERS(i) team_members[i]
#define TM_UUID(i)  team_members[i].user_uuid
#define TM_NAME(i)  team_members[i].user_name
#define TM_LOG(i)  team_members[i].is_logged
#define TM_CON(i)  team_members[i].is_connected
#define TM_U_TEAM(i)  team_members[i].user_teams
#define TM_U_TEAMR(i, j) team_members[i].user_teams[j]

//Teams from user
#define UTEAMS(i) user_teams[i]
#define UT_UUID(i) user_teams[i].team_uuid
#define UT_NAME(i) user_teams[i].team_name
#define UT_DESC(i) user_teams[i].team_description
#define UT_MEMB(i, j) user_teams[i].team_members[j]
#define UT_CHAN(i, j) user_teams[i].team_channels[j]

//Teams from server
#define STEAMS(i) server->teams[i]
#define ST_UUID(i) server->teams[i].team_uuid
#define ST_NAME(i) server->teams[i].team_name
#define ST_DESC(i) server->teams[i].team_description
#define ST_MEMB(i, j) server->teams[i].team_members[j]
#define ST_CHAN(i, j) server->teams[i].team_channels[j]

typedef struct s_team {
    char team_uuid[UUID_STR_LEN];
    char team_name[MAX_NAME_LENGTH];
    char team_description[MAX_DESCRIPTION_LENGTH];
    struct user_t *team_members;
    channel_t *team_channels;
} team_t;


//////////// USERS ////////////
// Users info only
#define USERS(i) users[i]
#define U_SOCKET(i) users[i].client_socket
#define U_UUID(i) users[i].user_uuid
#define U_NAME(i) users[i].user_name
#define U_LOG(i) users[i].is_logged
#define U_CON(i) users[i].is_connected
#define U_TEAM(i, j) users[i].user_teams[j]

// Users from server
#define SU_SERS(i) server->users[i]
#define SU_SOCKET(i) server->users[i].client_socket
#define SU_UUID server->users[i].user_uuid
#define SU_NAME server->users[i].user_name
#define SU_LOG server->users[i].is_logged
#define SU_CON server->users[i].is_connected
#define SU_TEAM(i) server->users[i].user_teams
#define SU_TEAMR(i, j) server->users[i].user_teams[j]

typedef struct s_user {
    int client_socket;
    char user_uuid[UUID_STR_LEN];
    char user_name[MAX_NAME_LENGTH];
    bool is_logged;
    bool is_connected;
    team_t *user_teams;
} user_t;


//////////// SERVER ////////////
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

int my_intlen(int *array);


void init_structures(server_t *server);

//////////// CLOSE ////////////
void close_server(server_t *server);
void close_users(server_t *server);
void close_user_teams(server_t *server, int *rank);
void close_users_team_members(server_t *server, int *rank);
void close_users_team_channels(server_t *server, int *rank);
void close_user_team_threads(server_t *server, int *rank);
void close_ut_threads_comments(server_t *server, int *rank);

void close_teams(server_t *server);
void close_teams_users(server_t *server, int *rank);
void close_teams_channels(server_t *server, int *rank);
