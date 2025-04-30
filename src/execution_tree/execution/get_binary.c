/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get binary
*/

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>

#include "env.h"
#include "execution_tree.h"

char *get_expected_path(const char *path_var, const char *command)
{
    char *path = malloc(sizeof(char) *
        (strlen(path_var) + strlen(command) + 2));

    if (path == NULL)
        return NULL;
    strcpy(path, path_var);
    strcat(path, "/");
    strcat(path, command);
    return path;
}

char *parse_path(char *path, const char *command)
{
    const char *token = strtok(path, ":");
    char *expected_path;

    while (token != NULL) {
        expected_path = get_expected_path(token, command);
        if (expected_path == NULL)
            return NULL;
        if (access(expected_path, F_OK) == 0)
            return expected_path;
        free(expected_path);
        token = strtok(NULL, ":");
    }
    return NULL;
}

static char *get_var_path(const environment_t *envp)
{
    local_variable_t *local_var = envp->local_variables;

    while (local_var != NULL) {
        if (strncmp(local_var->name, LOCAL_PATH_VAR, 4) == 0)
            return local_var->value;
        local_var = local_var->next;
    }
    return NULL;
}

char *get_binary(const char *command, const environment_t *envp)
{
    const env_var_t *path_var = NULL;
    char *path_value = NULL;
    char *binary_path = NULL;
    char *local_path = get_var_path(envp);

    if (local_path != NULL) {
        path_value = strdup(local_path);
    } else {
        path_var = get_env_var(envp, PATH_ENV_VAR);
        if (path_var == NULL) {
            path_value = strdup(DEFAULT_PATH);
        } else
            path_value = strdup(path_var->value);
    }
    if (path_value == NULL)
        return NULL;
    binary_path = parse_path(path_value, command);
    free(path_value);
    return binary_path;
}
