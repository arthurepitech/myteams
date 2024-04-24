/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** split_input
*/

#include "../include/server_config.h"

char **split_input(char *input)
{
    char **result = malloc(sizeof(char *) * 3);
    if (result == NULL) {
        perror("Failed to allocate memory");
        return NULL;
    }

    // Initialiser tous les pointeurs à NULL
    for (int i = 0; i < 3; i++) {
        result[i] = NULL;
    }

    int index = 0;
    char *token = strtok(input, " ");

    // Extraire la commande, qui doit toujours être présente
    if (token == NULL) {
        free(result);
        return NULL; // Si la commande est absente, on retourne NULL
    }

    result[index] = malloc(strlen(token) + 1);
    if (result[index] == NULL) {
        perror("Failed to allocate memory");
        free(result);
        return NULL;
    }
    strcpy(result[index++], token);

    // Traitement des arguments
    while ((token = strtok(NULL, "\"")) != NULL && index < 3) {
        // Ignorer les espaces qui peuvent exister après le " et avant le prochain token
        if (token[0] == ' ') {
            continue;
        }
        result[index] = malloc(strlen(token) + 1);
        if (result[index] == NULL) {
            perror("Failed to allocate memory");
            // Libération de la mémoire en cas d'erreur
            for (int i = 0; i < index; i++) {
                free(result[i]);
            }
            free(result);
            return NULL;
        }
        strcpy(result[index++], token);
    }

    return result;
}
