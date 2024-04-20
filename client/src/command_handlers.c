/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** command_handlers
*/

#include "../include/client_functions.h"

void handle_create(int sockfd, char *buffer, fd_set read_fds)
{
    char *type;
    char **response;

    type = strtok(NULL, " ");
    response = NULL;
    if (strcmp(type, "team") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            receive_from_server(sockfd, &response);
            
        }
        client_event_team_created(response[0], response[1], response[2]);
    } else if (strcmp(type, "channel") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            receive_from_server(sockfd, &response);
        }
        client_event_channel_created(response[0], response[1], response[2]);
    } else if (strcmp(type, "thread") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            receive_from_server(sockfd, &response);
        }
        time_t timeValue = (time_t)strtol(response[2], NULL, 10);
        client_event_thread_created(response[0], response[1], timeValue, response[3], response[4]);
    } else if (strcmp(type, "reply") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &read_fds)) {
            receive_from_server(sockfd, &response);
        }
        time_t timeValue = (time_t)strtol(response[2], NULL, 10);
        client_print_reply_created(response[0], response[1], timeValue, response[3]);
    }
}

void handle_login(int sockfd, char *buffer, fd_set readfds)
{
    char **response;

    send_to_server(sockfd, buffer);
    response = NULL;
    if (FD_ISSET(sockfd, &readfds)) {
        receive_from_server(sockfd, &response);
    }
    client_event_logged_in(response[0], response[1]);
}

void handle_logout(int sockfd, char *buffer, fd_set readfds)
{
    char **response;

    send_to_server(sockfd, buffer);
    response = NULL;
    if (FD_ISSET(sockfd, &readfds)) {
        receive_from_server(sockfd, &response);
    }

    client_event_logged_out(response[0], response[1]);
}

void handle_list(int sockfd, char *buffer, fd_set readfds)
{
    char *type;
    char **response;

    type = strtok(NULL, " ");
    response = NULL;
    if (strcmp(type, "team") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        client_print_teams(response[0], response[1], response[2]);
    } else if (strcmp(type, "channel") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        client_team_print_channels(response[0], response[1], response[2]);
    } else if (strcmp(type, "thread") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        time_t timeValue = (time_t)strtol(response[2], NULL, 10);
        client_channel_print_threads(response[0], response[1], timeValue, response[3], response[4]);
    } else if (strcmp(type, "reply") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        time_t timeValue = (time_t)strtol(response[2], NULL, 10);
        client_thread_print_replies(response[0], response[1], timeValue, response[3]);
    }
}

void handle_info(int sockfd, char * buffer, fd_set readfds)
{
    char *type;
    char **response;

    type = strtok(NULL, " ");
    response = NULL;
    if (strcmp(type, "team") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        client_print_team(response[0], response[1], response[2]);
    } else if (strcmp(type, "channel") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        client_print_channel(response[0], response[1], response[2]);
    } else if (strcmp(type, "thread") == 0) {
        send_to_server(sockfd, buffer);
        if (FD_ISSET(sockfd, &readfds)) {
            receive_from_server(sockfd, &response);
        }
        time_t timeValue = (time_t)strtol(response[2], NULL, 10);
        client_print_thread(response[0], response[1], timeValue, response[3], response[4]);
    } else {
        
    }
}
