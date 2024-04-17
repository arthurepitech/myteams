#include "../server/include/server_config.h"

#define BUFFER_SIZE 1024

typedef void (*CommandHandler)(char *buffer);

// Command structure linking command text to handler functions
typedef struct {
    char *command;
    CommandHandler handler;
} Command;

// Command Handlers
void handle_create(char *buffer);
void handle_login(char *buffer);
void handle_logout(char *buffer);
void handle_list(char *buffer);
void handle_info(char *buffer);
void handle_other_commands(char *buffer, char *command);

// Array of commands
Command commands[] = {
    {"/create", handle_create},
    {"/login", handle_login},
    {"/logout", handle_logout},
    {"/list", handle_list},
    {"/info", handle_info},
    {NULL, NULL} // Sentinel to mark the end of the array
};

int setup_connection(int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Cannot create socket");
        return -1;
    }
    return sockfd;
}

void handle_create(char *buffer) {
    char *type;
    char *team_name;
    char *team_description;
    char *channel_name;
    char *thread_title;
    char *thread_body;
    char *reply_body;

    type = strtok(NULL, " ");
    if (strcmp(type, "team") == 0) {
        team_name = strtok(NULL, " ");
        team_description = strtok(NULL, " ");
        server_event_team_created("team_uuid", team_name, "user_uuid");
    } else if (strcmp(type, "channel") == 0) {
        channel_name = strtok(NULL, " ");
        server_event_channel_created("team_uuid", "channel_uuid", channel_name);
    } else if (strcmp(type, "thread") == 0) {
        thread_title = strtok(NULL, " ");
        thread_body = strtok(NULL, " ");
        server_event_thread_created("channel_uuid", "thread_uuid", "user_uuid", thread_title, thread_body);
    } else if (strcmp(type, "reply") == 0) {
        reply_body = strtok(NULL, " ");
        server_event_reply_created("thread_uuid", "user_uuid", reply_body);
    }
}

void handle_login(char *buffer) {
    char *username;

    username = strtok(NULL, " ");
    server_event_logged_in("user_uuid", username);
}

void handle_logout(char *buffer) {
    server_event_logged_out("user_uuid");
}

void handle_list(char *buffer) {
    char *type;

    type = strtok(NULL, " ");
    if (strcmp(type, "team") == 0) {
        server_event_team_list("user_uuid");
    } else if (strcmp(type, "channel") == 0) {
        server_event_channel_list("team_uuid");
    }
    if (strcmp(type, "thread") == 0) {
        server_event_thread_list("channel_uuid");
    } else if (strcmp(type, "reply") == 0) {
        server_event_reply_list("thread_uuid");
    }
}

void handle_info(char *buffer) {
    char *type;

    type = strtok(NULL, " ");

    if (strcmp(type, "team") == 0) {
        server_event_team_info("team_uuid");
    } else if (strcmp(type, "channel") == 0) {
        server_event_channel_info("channel_uuid");
    }
    if (strcmp(type, "thread") == 0) {
        server_event_thread_info("thread_uuid");
    } else if (strcmp(type, "reply") == 0) {
        server_event_reply_info("reply_uuid");
    }
}

void handle_other_commands(char *buffer, char *command) {
    char *message;
    char *username;

    if (strcmp(command, "/users") == 0) {
        server_event_user_list();
    } else if (strcmp(command, "/messages") == 0) {
        server_event_message_list();
    } else if (strcmp(command, "/send") == 0) {
        message = strtok(NULL, " ");
        server_event_message_sent("user_uuid", message);
    } else if (strcmp(command, "/user") == 0) {
        username = strtok(NULL, " ");
        server_event_user_info(username);
    } else if (strcmp(command, "/help") == 0) {
        server_event_help();
    } else {
        printf("Unknown command\n");
    }
}

void handle_command(char *buffer) {
    char *command = strtok(buffer, " ");
    for (int i = 0; commands[i].command != NULL; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            commands[i].handler(buffer);
            return;
        }
    }
    handle_other_commands(buffer, command);
}

int main(int ac, char **av) {
    int port;
    int sockfd;
    int server_fd;
    struct sockaddr_in server_addr;
    char *buffer;

    if (ac != 3) {
        fprintf(stderr, "Usage: %s <port>\n", av[0]);
        return 84;
    }
    port = atoi(av[2]);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = av[1];
    if (port <= 0) {
        fprintf(stderr, "Please provide a valid port number.\n");
        return 84;
    }
    sockfd = setup_connection(port);
    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (sockfd < 0)
        return 84;
    buffer = malloc(BUFFER_SIZE);
    if (!buffer) {
        perror("Failed to allocate memory");
        close(sockfd);
        return 84;
    }
    while (true) {
        getline(&buffer, BUFFER_SIZE, stdin);
        handle_command(buffer);
    }
    free(buffer);
    close(sockfd);
    return 0;
}
