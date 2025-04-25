/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** comman into string array
*/

#include <stdlib.h>

#include "command_tokenizing.h"

char **command_into_string_array(command_token_t **command)
{
    const int len = get_command_len(command);
    char **formatted_command = malloc(sizeof(char *) * (len + 1));

    if (formatted_command == NULL)
        return NULL;
    for (int i = 0; i < len; i++)
        formatted_command[i] = command[i]->token;
    formatted_command[len] = NULL;
    return formatted_command;
}
