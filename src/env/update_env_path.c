/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** update_paths
*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "env.h"
#include "execution_tree.h"

static env_var_t *find_env_var(env_var_t *head, const char *name)
{
    while (head) {
        if (strcmp(head->var, name) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

static int update_existing_path(env_var_t *path_env_var, const char *new_path)
{
    char *new_value = NULL;

    if (!path_env_var || !new_path)
        return EXIT_FAILURE;
    new_value = strdup(new_path);
    if (new_value == NULL)
        return EXIT_FAILURE;
    if (path_env_var->value)
        free(path_env_var->value);
    path_env_var->value = new_value;
    return EXIT_SUCCESS;
}

void update_env_path(local_variable_t *path_var, environment_t *env)
{
    env_var_t *path_env_var = NULL;
    char *new_value = NULL;

    if (!path_var || !env || !path_var->value || !env->variables ||
        strlen(path_var->value) == 0)
        return;
    path_env_var = find_env_var(*env->variables, PATH_ENV_VAR);
    if (path_env_var && path_env_var->var) {
        update_existing_path(path_env_var, path_var->value);
    } else {
        new_value = strdup(path_var->value);
        if (new_value == NULL)
            return;
        if (add_env_var(env, PATH_ENV_VAR, new_value) != 0) {
            free(new_value);
            return;
        }
    }
}
