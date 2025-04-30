/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** add new token node
*/

#include <stdlib.h>

#include "command_tokenizing.h"

static command_token_node_t *get_last_token(command_token_node_t **tokenized)
{
    command_token_node_t *current = *tokenized;

    if (current == NULL)
        return NULL;
    while (current->next != NULL)
        current = current->next;
    return current;
}

static command_token_node_t *allocate_new_token(command_token_t *new_token)
{
    command_token_node_t *new_token_node =
        malloc(sizeof(command_token_node_t));

    if (new_token_node == NULL)
        return NULL;
    new_token_node->command_token = new_token;
    new_token_node->next = NULL;
    return new_token_node;
}

void add_token_node(command_token_node_t **tokenized,
    command_token_t *new_token)
{
    command_token_node_t *current;

    if (tokenized == NULL)
        return;
    current = *tokenized;
    if (current == NULL) {
        *tokenized = allocate_new_token(new_token);
    } else {
        current = get_last_token(tokenized);
        current->next = allocate_new_token(new_token);
    }
}
