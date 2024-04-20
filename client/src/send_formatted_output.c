/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** send_formatted_output
*/

#include "../include/client_info.h"

void send_formatted_output(int socket, char *output)
{
    send(socket, output, strlen(output), 0);
}
