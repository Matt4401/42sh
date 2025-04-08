/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get home directory
*/

#include <stddef.h>
#include <string.h>

#include "shell_context.h"

char *get_home_directory(const shell_context_t *shell_context)
{
    const env_var_t *home_var = get_env_var(shell_context->env, HOME_ENV_VAR);

    if (home_var == NULL)
        return NULL;
    return strdup(home_var->value);
}
