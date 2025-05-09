/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for get_tokenized_command function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>
#include "command_tokenizing.h"
#include "shell_context.h"

static shell_context_t *create_test_shell_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));
    env_var_t *var1 = malloc(sizeof(env_var_t));

    var1->var = strdup("USER");
    var1->value = strdup("test_user");
    var1->next = NULL;

    *variables = var1;
    env->variables = variables;
    env->local_variables = NULL;

    context->env = env;
    context->history = NULL;

    return context;
}

static void free_test_shell_context(shell_context_t *context)
{
    env_var_t *current = *context->env->variables;
    env_var_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->var);
        free(current->value);
        free(current);
        current = next;
    }

    free(context->env->variables);
    free(context->env);
    free(context);
}

static void free_tokenized_command_list(command_token_node_t **tokenized_command)
{
    if (tokenized_command) {
        free_tokenized_command(tokenized_command);
    }
}

Test(get_tokenized_command, simple_command)
{
    const char *command = "ls -l /home";
    shell_context_t *context = create_test_shell_context();

    command_token_node_t **tokenized_command = get_tokenized_command(command, context);

    cr_assert_not_null(tokenized_command, "Expected tokenized_command to not be NULL");
    cr_assert_not_null(*tokenized_command, "Expected tokenized_command list to not be NULL");

    command_token_node_t *current = *tokenized_command;
    cr_assert_str_eq(current->command_token->token, "ls", "Expected first token to be 'ls'");
    current = current->next;
    cr_assert_str_eq(current->command_token->token, "-l", "Expected second token to be '-l'");
    current = current->next;
    cr_assert_str_eq(current->command_token->token, "/home", "Expected third token to be '/home'");
    cr_assert_null(current->next, "Expected no more tokens in the list");

    free_tokenized_command_list(tokenized_command);
    free_test_shell_context(context);
}

Test(get_tokenized_command, command_with_variable)
{
    const char *command = "echo $USER";
    shell_context_t *context = create_test_shell_context();

    command_token_node_t **tokenized_command = get_tokenized_command(command, context);

    cr_assert_not_null(tokenized_command, "Expected tokenized_command to not be NULL");
    cr_assert_not_null(*tokenized_command, "Expected tokenized_command list to not be NULL");

    command_token_node_t *current = *tokenized_command;
    cr_assert_str_eq(current->command_token->token, "echo", "Expected first token to be 'echo'");
    current = current->next;
    cr_assert_str_eq(current->command_token->token, "test_user", "Expected second token to be 'test_user'");

    free_tokenized_command_list(tokenized_command);
    free_test_shell_context(context);
}

Test(get_tokenized_command, invalid_parentheses)
{
    const char *command = "echo (ls)";
    shell_context_t *context = create_test_shell_context();

    command_token_node_t **tokenized_command = get_tokenized_command(command, context);

    cr_assert_not_null(tokenized_command, "Expected tokenized_command to be NULL for invalid parentheses");

    free_test_shell_context(context);
}

Test(get_tokenized_command, empty_command)
{
    const char *command = "";
    shell_context_t *context = create_test_shell_context();

    command_token_node_t **tokenized_command = get_tokenized_command(command, context);

    cr_assert_not_null(tokenized_command, "Expected tokenized_command to not be NULL for empty command");
    cr_assert_null(*tokenized_command, "Expected tokenized_command list to be NULL for empty command");

    free_tokenized_command_list(tokenized_command);
    free_test_shell_context(context);
}
