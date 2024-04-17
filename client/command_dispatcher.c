#include "include/client_functions.h"

void handle_command(int sockfd, char *buffer) {
    char *command = strtok(buffer, " ");
    for (int i = 0; commands[i].command != NULL; i++) {
        if (strcmp(command, commands[i].command) == 0) {
            commands[i].handler(sockfd, buffer);
            return;
        }
    }
    handle_other_commands(sockfd, buffer, command);
}
