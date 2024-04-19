#include "include/client_functions.h"

void handle_create(int sockfd, char *buffer)
{
    char *type;
    char *team_name;
    char *team_description;
    char *channel_name;
    char *thread_title;
    char *thread_body;
    char *reply_body;
    ThreadInfo info;

    type = strtok(NULL, " ");
    if (strcmp(type, "team") == 0) {
        team_name = strtok(NULL, " ");
        team_description = strtok(NULL, " ");
        server_event_team_created(sockfd, "team_uuid", team_name, "user_uuid");
    } else if (strcmp(type, "channel") == 0) {
        channel_name = strtok(NULL, " ");
        server_event_channel_created(sockfd, "team_uuid", "channel_uuid", channel_name);
    } else if (strcmp(type, "thread") == 0) {
        thread_title = strtok(NULL, " ");
        thread_body = strtok(NULL, " ");
        info = {
            .channel_uuid = generate_uuid(),
            .thread_uuid = generate_uuid(),
            .user_uuid = generate_uuid(),
            .thread_title = thread_title,
            .thread_body = thread_body
        };
        server_event_thread_created(sockfd, &info);
    } else if (strcmp(type, "reply") == 0) {
        reply_body = strtok(NULL, " ");
        server_event_reply_created(sockfd, "thread_uuid", "user_uuid", reply_body);
    }
}

void handle_login(int sockfd, char *buffer)
{
    char *username;

    username = strtok(NULL, " ");
    server_event_logged_in(sockfd, "user_uuid", username);
}

void handle_logout(int sockfd, char *buffer) {
    server_event_logged_out(sockfd, "user_uuid");
}

void handle_list(int sockfd, char *buffer)
{
    char *type;

    type = strtok(NULL, " ");
    if (strcmp(type, "team") == 0) {
        server_event_team_list(sockfd, "user_uuid");
    } else if (strcmp(type, "channel") == 0) {
        server_event_channel_list(sockfd, "team_uuid");
    } if (strcmp(type, "thread") == 0) {
        server_event_thread_list(sockfd, "channel_uuid");
    } else if (strcmp(type, "reply") == 0) {
        server_event_reply_list(sockfd, "thread_uuid");
    }
}

void handle_info(int sockfd, char *buffer)
{
    char *type;

    type = strtok(NULL, " ");
    if (strcmp(type, "team") == 0) {
        server_event_team_info(sockfd, "team_uuid");
    } else if (strcmp(type, "channel") == 0) {
        server_event_channel_info(sockfd, "channel_uuid");
    } if (strcmp(type, "thread") == 0) {
        server_event_thread_info(sockfd, "thread_uuid");
    } else if (strcmp(type, "reply") == 0) {
        server_event_reply_info(sockfd, "reply_uuid");
    }
}
