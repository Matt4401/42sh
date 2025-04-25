/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle execution
*/

#include <stdlib.h>

#include "command_tokenizing.h"
#include "execution_tree.h"

int handle_execution(const char *command, const shell_context_t *shell_context)
{
    command_token_t **tokenized_command =
        get_tokenized_command(command, shell_context);
    exec_tree_t *execution_tree;
    int return_value;

    if (tokenized_command == NULL)
        return EXIT_FAILURE;
    execution_tree = build_execution_tree(tokenized_command, shell_context);
    if (execution_tree == NULL)
        return EXIT_FAILURE;
    return_value = execute_tree(execution_tree, shell_context);
    free_execution_tree(execution_tree);
    free_tokenized_command(tokenized_command);
    return return_value;
}
