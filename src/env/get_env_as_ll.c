/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get env as linked list
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "env.h"

static environment_t *build_env_from_envp(environment_t *env, char **envp)
{
    char *tmp = NULL;
    const char *var = NULL;
    const char *val = NULL;

    for (int i = 0; envp[i] != NULL; i++) {
        tmp = strdup(envp[i]);
        if (tmp == NULL) {
            free_env(env);
            return NULL;
        }
        var = strtok(tmp, "=");
        val = strtok(NULL, "\n");
        add_env_var(env, var, val);
        free(tmp);
    }
    return env;
}

environment_t *get_env_as_ll(char **envp)
{
    environment_t *env = create_env();

    if (envp == NULL || env == NULL || envp[0] == NULL) {
        if (envp[0] == NULL) {
            env = build_default_env(env);
            env->local_variables = init_internal_variables(true);
            return env;
        }
        return NULL;
    }
    env->local_variables = init_internal_variables(false);
    return build_env_from_envp(env, envp);
}
