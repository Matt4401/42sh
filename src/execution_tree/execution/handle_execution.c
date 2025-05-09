/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** handle execution
*/

#include <stdio.h>
#include <stdlib.h>

#include "command_tokenizing.h"
#include "execution_tree.h"
#include "history.h"

static int init_execution(const char *cmd, const shell_context_t *shell,
    command_token_node_t ***token, char **substituted_history)
{
    *substituted_history =
    handle_history_substitution(cmd, shell->history);
    if (*substituted_history == NULL) {
        return 1;
    }
    *token = get_tokenized_command(*substituted_history, shell);
    add_history_record(shell->history, *substituted_history);
    if (*token == NULL) {
        free(*substituted_history);
        return 1;
    }
    return 0;
}

int handle_execution(const char *command, const shell_context_t *shell_context)
{
    command_token_node_t **tokenized_command;
    exec_tree_t *execution_tree;
    int exit_status;
    char *substituted_history;

    if (init_execution(command, shell_context,
        &tokenized_command, &substituted_history) == 1) {
        return EXIT_FAILURE;
    }
    execution_tree = build_execution_tree(tokenized_command, shell_context);
    if (execution_tree == NULL) {
        free_tokenized_command(tokenized_command);
        free(substituted_history);
        return EXIT_FAILURE;
    }
    exit_status = execute_tree(execution_tree, shell_context);
    free_execution_tree(execution_tree);
    free_tokenized_command(tokenized_command);
    free(substituted_history);
    return exit_status;
}
