/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** split string array
*/

#include <command_tokenizing.h>
#include <stdlib.h>

#include "execution_tree.h"

static bool allocate_splits(string_array_split_t *split)
{
    split->left = malloc(sizeof(command_token_node_t *));
    if (split->left == NULL)
        return false;
    split->right = malloc(sizeof(command_token_node_t *));
    if (split->right == NULL) {
        free(split->left);
        return false;
    }
    *split->left = NULL;
    *split->right = NULL;
    return true;
}

string_array_split_t *split_command(command_token_node_t **command,
    const int split_idx)
{
    string_array_split_t *split = malloc(sizeof(string_array_split_t));
    int idx = 0;
    command_token_node_t *current;

    if (split == NULL || !allocate_splits(split))
        return NULL;
    current = *command;
    while (current != NULL) {
        if (idx < split_idx)
            add_token_node(split->left, current->command_token);
        if (idx > split_idx)
            add_token_node(split->right, current->command_token);
        idx++;
        current = current->next;
    }
    return split;
}
