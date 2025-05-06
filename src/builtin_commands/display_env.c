/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** display env
*/

#include <stdio.h>
#include <stdlib.h>

#include "env.h"
#include "shell_context.h"

int display_env(char **command, const int nb_args,
    shell_context_t *shell_context)
{
    const env_var_t *current;

    if (command == NULL || nb_args == 0 ||
        shell_context->env == NULL || shell_context->history == NULL)
        return EXIT_FAILURE;
    current = *shell_context->env->variables;
    while (current != NULL) {
        printf("%s=%s\n", current->var, current->value);
        current = current->next;
    }
    return 0;
}
