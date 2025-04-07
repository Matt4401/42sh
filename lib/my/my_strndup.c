/*
** EPITECH PROJECT, 2024
** my strdup
** File description:
** lib
*/

#include <stdlib.h>

#include "my.h"

char *my_strndup(const char *str, const int size)
{
    const int source_str_len = my_strlen(str);
    const int final_size = source_str_len > size ? size : source_str_len;
    char *new_str = malloc(sizeof(char) * (final_size + 1));

    if (new_str == NULL)
        return NULL;
    my_strncpy(new_str, str, final_size);
    return new_str;
}
