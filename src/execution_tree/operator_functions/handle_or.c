/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** handle pipe
*/

#include <stdio.h>
#include <stdlib.h>

#include "execution_tree.h"

int handle_or(const exec_tree_t *left_child, const exec_tree_t *right_child,
    const shell_context_t *shell_context)
{
    if (left_child == NULL || right_child == NULL) {
        fprintf(stderr, "Invalid null command.\n");
        return EXIT_FAILURE;
    }
    if (execute_tree(left_child, shell_context) == 0)
        return EXIT_SUCCESS;
    return execute_tree(right_child, shell_context);
}
