/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** execute tree
*/

#include <stdlib.h>

#include "execution_tree.h"

int execute_tree(const exec_tree_t *tree, shell_context_t *shell_context)
{
    if (shell_context->has_exited)
        return shell_context->last_exit_status;
    if (tree == NULL)
        return EXIT_FAILURE;
    if (tree->operator == NULL)
        return handle_default_execution(tree, shell_context);
    return tree->operator->associated_function(tree->left_child,
        tree->right_child, shell_context);
}
