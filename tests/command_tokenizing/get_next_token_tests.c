/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for get_next_token function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "command_tokenizing.h"

static environment_t *create_test_environment(void)
{
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));
    env_var_t *var1 = malloc(sizeof(env_var_t));

    var1->var = strdup("USER");
    var1->value = strdup("test_user");
    var1->next = NULL;

    *variables = var1;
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

Test(get_next_token, single_word_token)
{
    const char *command = "ls -l /home";
    int idx = 0;
    environment_t *env = create_test_environment();

    command_token_t *token = get_next_token(command, &idx, env);

    cr_assert_not_null(token, "Expected token to not be NULL");
    cr_assert_str_eq(token->token, "ls", "Expected token to be 'ls', got '%s'", token->token);
    cr_assert_eq(idx, 2, "Expected idx to be 2 after parsing, got %d", idx);

    free(token->token);
    free(token);
    free_test_environment(env);
}

Test(get_next_token, token_with_spaces)
{
    const char *command = "   ls -l";
    int idx = 3; // Skip leading spaces
    environment_t *env = create_test_environment();

    command_token_t *token = get_next_token(command, &idx, env);

    cr_assert_not_null(token, "Expected token to not be NULL");
    cr_assert_str_eq(token->token, "ls", "Expected token to be 'ls', got '%s'", token->token);
    cr_assert_eq(idx, 5, "Expected idx to be 5 after parsing, got %d", idx);

    free(token->token);
    free(token);
    free_test_environment(env);
}

Test(get_next_token, variable_expansion)
{
    const char *command = "echo $USER";
    int idx = 5;
    environment_t *env = create_test_environment();

    command_token_t *token = get_next_token(command, &idx, env);

    cr_assert_not_null(token, "Expected token to not be NULL");
    cr_assert_str_eq(token->token, "test_user", "Expected token to be 'test_user', got '%s'", token->token);
    cr_assert_eq(idx, 14, "Expected idx to be 10 after parsing, got %d", idx);

    free(token->token);
    free(token);
    free_test_environment(env);
}

Test(get_next_token, special_character_token)
{
    const char *command = "echo && ls";
    int idx = 5;
    environment_t *env = create_test_environment();

    command_token_t *token = get_next_token(command, &idx, env);

    cr_assert_not_null(token, "Expected token to not be NULL");
    cr_assert_str_eq(token->token, "&&", "Expected token to be '&&', got '%s'", token->token);
    cr_assert_eq(idx, 7, "Expected idx to be 8 after parsing, got %d", idx);

    free(token->token);
    free(token);
    free_test_environment(env);
}
