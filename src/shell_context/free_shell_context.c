/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** free shell context
*/

#include <stdlib.h>

#include "shell_context.h"

void free_shell_context(shell_context_t *shell_context)
{
    if (shell_context == NULL)
        return;
    free_env(shell_context->env);
    free_history(shell_context->history);
    free(shell_context);
}
