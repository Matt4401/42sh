/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** free execution tree
*/

#include <stdlib.h>

#include "execution_tree.h"
#include "my.h"

void free_children(exec_tree_t *child)
{
    if (child == NULL)
        return;
    free_children(child->left_child);
    free_children(child->right_child);
    free(child->command);
    free(child);
}

void free_execution_tree(exec_tree_t *tree)
{
    free_children(tree->left_child);
    free_children(tree->right_child);
    free_double_ptr((void **) tree->command);
    free(tree);
}
