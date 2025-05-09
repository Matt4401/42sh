/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for update_env_path function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "env.h"

static environment_t *create_test_environment(void)
{
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));
    *variables = NULL;
    env->variables = variables;
    env->local_variables = NULL;
    return env;
}

static void free_test_environment(environment_t *env)
{
    env_var_t *current = *env->variables;
    env_var_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->var);
        free(current->value);
        free(current);
        current = next;
    }

    free(env->variables);
    free(env);
}

static local_variable_t *create_local_variable(const char *name, const char *value)
{
    local_variable_t *var = malloc(sizeof(local_variable_t));
    var->name = strdup(name);
    var->value = strdup(value);
    var->next = NULL;
    return var;
}

static void free_local_variable(local_variable_t *var)
{
    if (var) {
        free(var->name);
        free(var->value);
        free(var);
    }
}

Test(update_env_path, update_existing_path)
{
    environment_t *env = create_test_environment();
    add_env_var(env, "PATH", "/usr/bin");

    local_variable_t *path_var = create_local_variable("PATH", "/new/path");

    update_env_path(path_var, env);

    cr_assert_not_null(*env->variables, "Expected PATH variable to exist");
    cr_assert_str_eq((*env->variables)->value, "/new/path", "Expected PATH value to be updated to '/new/path'");

    free_local_variable(path_var);
    free_test_environment(env);
}

Test(update_env_path, add_new_path_variable)
{
    environment_t *env = create_test_environment();
    local_variable_t *path_var = create_local_variable("PATH", "/new/path");

    update_env_path(path_var, env);

    cr_assert_not_null(*env->variables, "Expected PATH variable to be added");
    cr_assert_str_eq((*env->variables)->var, "PATH", "Expected variable name to be 'PATH'");
    cr_assert_str_eq((*env->variables)->value, "/new/path", "Expected PATH value to be '/new/path'");

    free_local_variable(path_var);
    free_test_environment(env);
}

Test(update_env_path, null_local_variable)
{
    environment_t *env = create_test_environment();

    update_env_path(NULL, env);

    cr_assert_null(*env->variables, "Expected no changes to environment when local variable is NULL");

    free_test_environment(env);
}

Test(update_env_path, null_environment)
{
    local_variable_t *path_var = create_local_variable("PATH", "/new/path");

    update_env_path(path_var, NULL);

    // No crash should occur
    free_local_variable(path_var);
}

Test(update_env_path, empty_local_variable_value)
{
    environment_t *env = create_test_environment();
    local_variable_t *path_var = create_local_variable("PATH", "");

    update_env_path(path_var, env);

    cr_assert_null(*env->variables, "Expected no changes to environment when local variable value is empty");

    free_local_variable(path_var);
    free_test_environment(env);
}

Test(update_env_path, no_variables_in_environment)
{
    environment_t *env = create_test_environment();
    local_variable_t *path_var = create_local_variable("PATH", "/new/path");

    update_env_path(path_var, env);

    cr_assert_not_null(*env->variables, "Expected PATH variable to be added");
    cr_assert_str_eq((*env->variables)->var, "PATH", "Expected variable name to be 'PATH'");
    cr_assert_str_eq((*env->variables)->value, "/new/path", "Expected PATH value to be '/new/path'");

    free_local_variable(path_var);
    free_test_environment(env);
}