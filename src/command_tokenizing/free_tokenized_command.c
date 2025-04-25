/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** free tokenized command
*/

#include <stdlib.h>

#include "command_tokenizing.h"

void free_tokenized_command(command_token_t **command)
{
    for (int i = 0; command[i] != NULL; i++) {
        free(command[i]->token);
        free(command[i]);
    }
    free(command);
}
