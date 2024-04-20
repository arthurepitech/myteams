/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** my_str_to_word_array
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *skip_spaces(char *str)
{
    while (*str && (*str == ' ' || *str == '\n')) {
        str++;
    }
    return str;
}

char *find_word_end(char *str)
{
    while (*str && *str != ' ' && *str != '\n') {
        str++;
    }
    return str;
}

int get_nb_words(char *input)
{
    int nb_words = 0;
    char *current = skip_spaces(input);

    while (*current) {
        current = find_word_end(current);
        nb_words++;
        current = skip_spaces(current);
    }
    return nb_words;
}

char **my_str_to_word_array(char *input)
{
    int nb_words = get_nb_words(input);
    char **args = malloc(sizeof(char *) * (nb_words + 1));
    char *current = skip_spaces(input);
    int word_index = 0;
    char *end = NULL;
    int word_length = 0;

    if (!input || *input == '\0' || nb_words == 0 || !args)
        return NULL;
    for (; word_index < nb_words; word_index++) {
        end = find_word_end(current);
        word_length = end - current;
        args[word_index] = malloc(word_length + 1);
        strncpy(args[word_index], current, word_length);
        // args[word_index][word_length] = '\0';
        current = skip_spaces(end);
    }
    args[word_index] = NULL;
    return args;
}
