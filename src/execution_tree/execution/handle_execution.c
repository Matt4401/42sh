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

int handle_execution(const char *command, const shell_context_t *shell_context)
{
    command_token_node_t **tokenized_command = get_tokenized_command(command);

    if (tokenized_command == NULL)
        return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
