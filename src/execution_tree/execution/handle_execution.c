/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle execution
*/

#include "execution_tree.h"

int handle_execution(const char *command, const shell_context_t *shell_context)
{
    exec_tree_t *execution_tree =
        build_execution_tree(command, shell_context);
    const int return_value = execute_tree(execution_tree, shell_context);

    free_execution_tree(execution_tree);
    return return_value;
}
