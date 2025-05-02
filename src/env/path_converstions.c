/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** path_converstions
*/

#include "env.h"

#include <stdlib.h>
#include <string.h>

char *tcsh_to_env_path(char *tcsh_input)
{
    size_t len = strlen(tcsh_input);
    char *converted = NULL;

    if (len < 2 || tcsh_input[0] != '(' || tcsh_input[len - 1] != ')')
        return NULL;
    converted = strndup(tcsh_input + 1, len - 2);
    if (!converted)
        return NULL;
    for (int i = 0; converted[i]; i++)
        if (converted[i] == ' ')
            converted[i] = ':';
    return converted;
}

char *env_to_tcsh_path(char *env_input)
{
    size_t len = strlen(env_input);
    char *converted = malloc(len + PARENTHESIS_SIZE + 1);
    int j = 1;

    if (!converted)
        return NULL;
    converted[0] = '(';
    for (int i = 0; i < (int)len; i++) {
        if (env_input[i] == ':')
            converted[j] = ' ';
        else
            converted[j] = env_input[i];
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
        return tcsh_to_env_path(input);
    else
        return env_to_tcsh_path(input);
}
