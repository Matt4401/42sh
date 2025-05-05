/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** set env var
*/

#include <stdio.h>
#include <stdlib.h>

#include "shell_context.h"

int unset_env_var(char **command, const int nb_args,
    shell_context_t *shell_context)
{
    if (command == NULL || nb_args == 0 ||
        shell_context->env == NULL || shell_context->history == NULL)
        return EXIT_FAILURE;
    if (nb_args < 2) {
        fprintf(stderr, "unsetenv: Too few arguments.\n");
        return EXIT_FAILURE;
    }
    for (int i = 1; i < nb_args; i++)
        delete_env_var(shell_context->env, command[i]);
    return 0;
}
