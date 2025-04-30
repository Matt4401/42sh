/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** free tokenized command
*/

#include <stdlib.h>

#include "command_tokenizing.h"

void free_command_token(command_token_t *command_token)
{
    free(command_token->token);
    free(command_token->inhibitor_intervals);
    free(command_token);
}

static void free_each_nodes(command_token_node_t *first_node)
{
    if (first_node == NULL)
        return;
    free_each_nodes(first_node->next);
    free_command_token(first_node->command_token);
    free(first_node);
}

void free_tokenized_command(command_token_node_t **command)
{
    command_token_node_t *first_node;

    if (command == NULL)
        return;
    first_node = *command;
    free_each_nodes(first_node);
    free(command);
}
