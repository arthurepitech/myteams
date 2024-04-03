/*
** EPITECH PROJECT, 2024
** myteams
** File description:
** my_intlen
*/

#include <stdlib.h>

int my_intlen(int *array)
{
    int i = 1;

    while (array[i] > 0)
        i++;
    return i;
}
