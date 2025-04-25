/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** split string array
*/

#include <command_tokenizing.h>
#include <stdlib.h>

#include "execution_tree.h"

static void allocate_splits(string_array_split_t *split, const int array_len,
    const int split_idx)
{
    if (split_idx == 0) {
        split->left = NULL;
    } else {
        split->left = malloc(sizeof(command_token_t *) * (split_idx + 1));
        split->left[split_idx] = NULL;
    }
    if (split_idx >= array_len - 1) {
        split->right = NULL;
    } else {
        split->right = malloc(sizeof(command_token_t *) *
            (array_len - split_idx));
        split->right[array_len - split_idx - 1] = NULL;
    }
}

string_array_split_t *split_command(command_token_t **command,
    const int split_idx)
{
    const int array_len = get_command_len(command);
    string_array_split_t *split = malloc(sizeof(string_array_split_t));
    int right_idx = 0;
    int left_idx = 0;

    if (split == NULL)
        return NULL;
    allocate_splits(split, array_len, split_idx);
    for (int i = 0; command[i] != NULL; i++) {
        if (i == split_idx)
            continue;
        if (i < split_idx) {
            split->left[left_idx] = command[i];
            left_idx++;
        } else {
            split->right[right_idx] = command[i];
            right_idx++;
        }
    }
    return split;
}
