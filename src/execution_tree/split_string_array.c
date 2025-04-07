/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** split string array
*/

#include <stdlib.h>

#include "execution_tree.h"

static int get_array_len(char **array)
{
    int len = 0;

    while (array[len] != NULL) {
        len++;
    }
    return len;
}

static void allocate_splits(string_array_split_t *split, const int array_len,
    const int split_idx)
{
    if (split_idx == 0) {
        split->left = NULL;
    } else {
        split->left = malloc(sizeof(char *) * (split_idx + 1));
        split->left[split_idx] = NULL;
    }
    if (split_idx >= array_len - 1) {
        split->right = NULL;
    } else {
        split->right = malloc(sizeof(char *) * (array_len - split_idx));
        split->right[array_len - split_idx - 1] = NULL;
    }
}

string_array_split_t *split_string_array(char **array, const int split_idx)
{
    const int array_len = get_array_len(array);
    string_array_split_t *split = malloc(sizeof(string_array_split_t));
    int right_idx = 0;
    int left_idx = 0;

    if (split == NULL)
        return NULL;
    allocate_splits(split, array_len, split_idx);
    for (int i = 0; array[i] != NULL; i++) {
        if (i == split_idx)
            continue;
        if (i < split_idx) {
            split->left[left_idx] = array[i];
            left_idx++;
        } else {
            split->right[right_idx] = array[i];
            right_idx++;
        }
    }
    return split;
}
