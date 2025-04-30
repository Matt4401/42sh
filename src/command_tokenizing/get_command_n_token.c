/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** get command n token
*/

#include "command_tokenizing.h"

command_token_t *get_command_n_token(command_token_node_t **command,
    const int n)
{
    const command_token_node_t *current = *command;
    int index = 0;

    while (current != NULL) {
        if (index == n)
            return current->command_token;
        index++;
        current = current->next;
    }
    return NULL;
}
