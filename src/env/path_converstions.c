/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** path_converstions
*/

#include "env.h"

#include <stdlib.h>
#include <string.h>

char *local_to_env_path_format(char *local_path)
{
    size_t len = strlen(local_path);
    char *converted = NULL;

    if (len < 2 || local_path[0] != '(' || local_path[len - 1] != ')')
        return NULL;
    converted = strndup(local_path + 1, len - 2);
    if (!converted)
        return NULL;
    for (int i = 0; converted[i]; i++)
        if (converted[i] == ' ')
            converted[i] = ':';
    return converted;
}

char *env_to_local_path_format(char *env_path)
{
    size_t len = strlen(env_path);
    char *converted = malloc(len + PARENTHESIS_SIZE + 1);
    int j = 1;

    if (!converted)
        return NULL;
    converted[0] = '(';
    for (int i = 0; i < (int)len; i++) {
        if (env_path[i] == ':')
            converted[j] = ' ';
        else
            converted[j] = env_path[i];
        j++;
    }
    converted[j] = ')';
    j++;
    converted[j] = '\0';
    return converted;
}

char *convert_path_format(char *input)
{
    if (!input || strlen(input) == 0)
        return NULL;
    if (input[0] == '(' && input[strlen(input) - 1] == ')')
        return local_to_env_path_format(input);
    else
        return env_to_local_path_format(input);
}
