/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** create shell context
*/

#include <stdlib.h>

#include "shell_context.h"
#include "alias.h"

shell_context_t *create_shell_context(char **envp)
{
    shell_context_t *shell_context = malloc(sizeof(shell_context_t));

    if (shell_context == NULL)
        return NULL;
    shell_context->env = get_env_as_ll(envp);
    shell_context->history = create_history();
    shell_context->alias_list = NULL;
    shell_context->last_exit_status = 0;
    load_aliases(&shell_context->alias_list);
    return shell_context;
}
