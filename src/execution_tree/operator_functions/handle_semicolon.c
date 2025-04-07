/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle semicolon
*/

#include <stddef.h>
#include <sys/wait.h>

#include "execution_tree.h"

int handle_semicolon(const exec_tree_t *left_child,
    const exec_tree_t *right_child, const shell_context_t *shell_context)
{
    if (left_child == NULL && right_child == NULL)
        return 0;
    if (left_child == NULL)
        return execute_tree(right_child, shell_context);
    if (right_child == NULL)
        return execute_tree(left_child, shell_context);
    execute_tree(left_child, shell_context);
    return execute_tree(right_child, shell_context);
}
