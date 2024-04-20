/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** split_input
*/

#include "../include/server_config.h"

char *copy_word(char *input)
{
    char *word = malloc(sizeof(char) * strlen(input) + 1);
    int i = 0;

    for (i = 0; input[i] != ' ' && input[i] != '\0' && input[i] != '\n'; i++)
        word[i] = input[i];
    return word;
}

char **check_basic_cases(char **tab, int nb_words)
{
    char **final = malloc(sizeof(char *) * 4);

    final[0] = NULL;
    if (nb_words == 1) {
        final[0] = copy_word(tab[0]);
        final[1] = NULL;
    }
    if (nb_words == 2) {
        final[0] = copy_word(tab[0]);
        final[1] = copy_word(tab[1]);
        final[2] = NULL;
    }
    if (nb_words == 3) {
        final[0] = copy_word(tab[0]);
        final[1] = copy_word(tab[1]);
        final[2] = copy_word(tab[2]);
        final[3] = NULL;
    }
    return final;
}

char **split_input(char *input)
{
    int nb_words = get_nb_words(input);
    char **tab = my_str_to_word_array(input);
    char **final = check_basic_cases(tab, nb_words);
    char *tmp = NULL;

    if (final[0] != NULL)
        return final;
    final[0] = copy_word(tab[0]);
    final[1] = copy_word(tab[1]);
    final[2] = copy_word(tab[2]);
    for (int i = 2; i < nb_words; i++) {
        tmp = copy_word(tab[i]);
        strcat(final[2], " ");
        strcat(final[2], tmp);
    }
    final[3] = NULL;
    return final;
}
