/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get nb args
*/

#include <stddef.h>

int get_nb_args(char **command)
{
    int count = 0;

    while (command[count] != NULL)
        count++;
    return count;
}
