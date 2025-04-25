/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle execution
*/

#include <command_formatting.h>
#include <stdlib.h>

#include "execution_tree.h"

int handle_execution(const char *command, const shell_context_t *shell_context)
{
    char **tokenized_command = get_formatted_command(command, shell_context);
    exec_tree_t *execution_tree;
    int return_value;

    if (tokenized_command == NULL)
        return EXIT_FAILURE;
    execution_tree = build_execution_tree(tokenized_command, shell_context);
    if (execution_tree == NULL)
        return EXIT_FAILURE;
    return_value = execute_tree(execution_tree, shell_context);
    free_execution_tree(execution_tree);
    return return_value;
}
