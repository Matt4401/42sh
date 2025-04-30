/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** extract_data
*/

#include "env.h"

#include <stdlib.h>
#include <string.h>

char *extract_name(const char *arg)
{
    char *equal = strchr(arg, '=');

    if (!equal)
        return strdup(arg);
    return strndup(arg, equal - arg);
}

char *extract_value(const char *arg)
{
    char *equal = strchr(arg, '=');

    if (!equal)
        return NULL;
    return strdup(equal + 1);
}
