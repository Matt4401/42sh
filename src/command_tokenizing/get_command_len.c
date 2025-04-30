/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** get command len
*/

#include "command_tokenizing.h"

int get_command_len(command_token_node_t **command)
{
    const command_token_node_t *current = *command;
    int len = 0;

    while (current != NULL) {
        len++;
        current = current->next;
    }
    return len;
}
