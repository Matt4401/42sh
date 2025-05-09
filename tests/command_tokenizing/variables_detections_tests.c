/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for expand_token_with_vars function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "command_tokenizing.h"

static environment_t *create_test_environment(void)
{
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));
    env_var_t *var1 = malloc(sizeof(env_var_t));
    env_var_t *var2 = malloc(sizeof(env_var_t));
    local_variable_t *local_var = malloc(sizeof(local_variable_t));

    var1->var = strdup("USER");
    var1->value = strdup("test_user");
    var1->next = var2;

    var2->var = strdup("HOME");
    var2->value = strdup("/home/test");
    var2->next = NULL;

    *variables = var1;
    env->variables = variables;

    local_var->name = strdup("LOCAL_VAR");
    local_var->value = strdup("local_value");
    local_var->next = NULL;

    env->local_variables = local_var;

    return env;
}

static void free_test_environment(environment_t *env)
{
    env_var_t *current_env = *env->variables;
    env_var_t *next_env;

    while (current_env != NULL) {
        next_env = current_env->next;
        free(current_env->var);
        free(current_env->value);
        free(current_env);
        current_env = next_env;
    }

    free(env->variables);

    local_variable_t *current_local = env->local_variables;
    local_variable_t *next_local;

    while (current_local != NULL) {
        next_local = current_local->next;
        free(current_local->name);
        free(current_local->value);
        free(current_local);
        current_local = next_local;
    }

    free(env);
}

static command_token_t *create_test_command_token(const char *token)
{
    command_token_t *command_token = malloc(sizeof(command_token_t));
    if (!command_token)
        return NULL;

    command_token->token = strdup(token);
    command_token->nb_intervals = 0;
    command_token->inhibitor_intervals = NULL;

    return command_token;
}

static void free_test_command_token(command_token_t *token)
{
    if (token->token)
        free(token->token);
    free(token);
}

Test(expand_token_with_vars, valid_env_variable)
{
    environment_t *env = create_test_environment();
    command_token_t *token = create_test_command_token("$USER");
    int idx = 0;

    command_token_t *result = expand_token_with_vars(env, token, &idx);

    cr_assert_not_null(result, "Expected result to not be NULL");
    cr_assert_str_eq(result->token, "test_user", "Expected token to be expanded to 'test_user', got '%s'", result->token);
    cr_assert_eq(idx, 4, "Expected idx to be updated correctly, got %d", idx);

    free_test_command_token(result);
    free_test_environment(env);
}

Test(expand_token_with_vars, undefined_variable, .init = cr_redirect_stderr)
{
    environment_t *env = create_test_environment();
    command_token_t *token = create_test_command_token("$UNDEFINED");
    int idx = 0;

    command_token_t *result = expand_token_with_vars(env, token, &idx);

    cr_assert_null(result, "Expected result to be NULL for undefined variable");

    free_test_command_token(token);
    free_test_environment(env);
}
