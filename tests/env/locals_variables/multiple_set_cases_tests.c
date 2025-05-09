/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for combine_set_arguments and handle_multiple_set functions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "env.h"
#include "execution_tree.h"

static shell_context_t *create_test_shell_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    environment_t *env = malloc(sizeof(environment_t));
    env_var_t **variables = malloc(sizeof(env_var_t *));

    *variables = NULL;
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

Test(handle_multiple_set, valid_set_with_equals)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"VAR", "=", "value", NULL};

    int result = handle_multiple_set(command, 3, context, 0);

    cr_assert_eq(result, 2, "Expected result to be 2 for valid set with '='");

    free_test_shell_context(context);
}

Test(handle_multiple_set, valid_set_without_equals)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"VAR=value", NULL};

    int result = handle_multiple_set(command, 1, context, 0);

    cr_assert_eq(result, 0, "Expected result to be 0 for valid set without '='");

    free_test_shell_context(context);
}

Test(handle_multiple_set, invalid_variable_name, .init = cr_redirect_stderr)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"1INVALID", NULL};

    int result = handle_multiple_set(command, 1, context, 0);

    cr_assert_eq(result, EXIT_FAILURE, "Expected result to be EXIT_FAILURE for invalid variable name");

    free_test_shell_context(context);
}

Test(handle_multiple_set, valid_variable_name_without_value)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"VAR", NULL};

    int result = handle_multiple_set(command, 1, context, 0);

    cr_assert_eq(result, 0, "Expected result to be 0 for valid variable name without value");

    free_test_shell_context(context);
}