/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** set env var
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "builtin_commands.h"
#include "env.h"
#include "execution_tree.h"
#include "shell_context.h"

static int add_var(environment_t *envp, const char *var, const char *value)
{
    env_var_t *target_var = get_env_var(envp, var);

    if (!check_env_var_syntax(var))
        return EXIT_FAILURE;
    if (target_var == NULL) {
        add_env_var(envp, var, value == NULL ? "" : value);
        return 0;
    }
    free(target_var->value);
    target_var->value = strdup(value == NULL ? "" : value);
    if (strcmp(var, PATH_ENV_VAR) == 0) {
        update_local_path(envp->local_variables, target_var->value);
    }
    return 0;
}

int set_env_var(char **command, const int nb_args,
    shell_context_t *shell_context)
{
    if (command == NULL || shell_context->env == NULL ||
        nb_args == 0 || shell_context->history == NULL)
        return EXIT_FAILURE;
    if (nb_args == 1) {
        display_env(command, nb_args, shell_context);
        return 0;
    }
    if (nb_args > 3) {
        fprintf(stderr, "setenv: Too many arguments.\n");
        return EXIT_FAILURE;
    }
    return add_var(shell_context->env, command[1],
        nb_args > 2 ? command[2] : NULL);
}
