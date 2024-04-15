/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** generate_uuid
*/

#include <uuid/uuid.h>

void generate_uuid(char *uuid_str)
{
    uuid_t uuid;

    uuid_generate_random(uuid);
    uuid_unparse_lower(uuid, uuid_str);
}
