/*
** EPITECH PROJECT, 2025
** lib
** File description:
** my_perror
*/

#include <stdbool.h>
#include <stdio.h>

#include "my.h"

void my_perror(const char *message, const char *error, const bool line_break)
{
    fprintf(stderr, "%s: %s.", message, error);
    if (line_break)
        fprintf(stderr, "\n");
}
