/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** generate_uuid
*/

#include <uuid/uuid.h>
#include <stdio.h>
#include <stdlib.h>

char *generate_uuid_string(void)
{
    uuid_t binuuid;
    char *uuid_str = malloc(37);

    if (uuid_str == NULL) {
        fprintf(stderr, "Failed to allocate memory for UUID string.\n");
        return NULL;
    }
    uuid_generate_random(binuuid);
    uuid_unparse_lower(binuuid, uuid_str);
    return uuid_str;
}
