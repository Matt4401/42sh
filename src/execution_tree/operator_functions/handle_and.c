/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** handle and
*/

#include <stdio.h>
#include <stdlib.h>

#include "execution_tree.h"

int handle_and(const exec_tree_t *left_child, const exec_tree_t *right_child,
    const shell_context_t *shell_context)
{
    int left_exit_status;

    if (right_child == NULL && left_child != NULL) {
        fprintf(stderr, "Invalid null command.\n");
        return EXIT_FAILURE;
    }
    if (left_child != NULL) {
        left_exit_status = execute_tree(left_child, shell_context);
        if (left_exit_status != 0)
            return left_exit_status;
    }
    return execute_tree(right_child, shell_context);
}
