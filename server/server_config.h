/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** server_config
*/

#pragma once

#define MAX_CLIENTS 300
#define BUFFER_SIZE 1024
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

typedef struct server_s {
    int sockfd;
    int client_sockets[MAX_CLIENTS];
    struct sockaddr_in serv_addr;
    fd_set readfds;
    int max_fd;
} server_t;

int my_server_loop(server_t *server);
server_t *init_server(int port);
void update_max_fd(server_t *server);
void accept_new_client(server_t *server);
void handle_client_activity(server_t *server, int i);
void close_server(server_t *server);
