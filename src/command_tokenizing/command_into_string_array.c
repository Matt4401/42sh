/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** comman into string array
*/

#include <stdlib.h>

#include "command_tokenizing.h"

char **command_into_string_array(command_token_node_t **command)
{
    const int len = get_command_len(command);
    char **formatted_command = malloc(sizeof(char *) * (len + 1));
    const command_token_node_t *current = *command;
    int idx = 0;

    if (formatted_command == NULL)
        return NULL;
    while (current != NULL) {
        formatted_command[idx] = current->command_token->token;
        idx++;
        current = current->next;
    }
    formatted_command[len] = NULL;
    return formatted_command;
}
