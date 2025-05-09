/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for set_function and related functions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "env.h"
#include "builtin_commands.h"

static shell_context_t *create_test_shell_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    environment_t *env = malloc(sizeof(environment_t));

    env->variables = NULL;
    env->local_variables = NULL;

    context->env = env;
    context->history = NULL;

    return context;
}

static void free_test_shell_context(shell_context_t *context)
{
    local_variable_t *current = context->env->local_variables;
    local_variable_t *next;

    while (current != NULL) {
        next = current->next;
        free(current->name);
        free(current->value);
        free(current);
        current = next;
    }

    free(context->env);
    free(context);
}

Test(set_function, add_new_variable)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"set", "VAR=value", NULL};

    int result = set_function(command, 2, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for adding a new variable");
    cr_assert_not_null(context->env->local_variables, "Expected local variable to be added");
    cr_assert_str_eq(context->env->local_variables->name, "VAR", "Expected variable name to be 'VAR'");
    cr_assert_str_eq(context->env->local_variables->value, "value", "Expected variable value to be 'value'");

    free_test_shell_context(context);
}

Test(set_function, update_existing_variable)
{
    shell_context_t *context = create_test_shell_context();
    add_or_update_var(context->env, "VAR=old_value");

    char *command[] = {"set", "VAR=new_value", NULL};
    int result = set_function(command, 2, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for updating an existing variable");
    cr_assert_not_null(context->env->local_variables, "Expected local variable to exist");
    cr_assert_str_eq(context->env->local_variables->name, "VAR", "Expected variable name to be 'VAR'");
    cr_assert_str_eq(context->env->local_variables->value, "new_value", "Expected variable value to be 'new_value'");

    free_test_shell_context(context);
}

Test(set_function, invalid_variable_name, .init = cr_redirect_stderr)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"set", "1INVALID=value", NULL};

    int result = set_function(command, 2, context);

    cr_assert_eq(result, EXIT_FAILURE, "Expected result to be EXIT_FAILURE for invalid variable name");

    free_test_shell_context(context);
}

Test(set_function, add_variable_without_value)
{
    shell_context_t *context = create_test_shell_context();
    char *command[] = {"set", "VAR", NULL};

    int result = set_function(command, 2, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for adding a variable without value");
    cr_assert_not_null(context->env->local_variables, "Expected local variable to be added");
    cr_assert_str_eq(context->env->local_variables->name, "VAR", "Expected variable name to be 'VAR'");
    cr_assert_null(context->env->local_variables->value, "Expected variable value to be NULL");

    free_test_shell_context(context);
}

Test(set_function, null_shell_context)
{
    char *command[] = {"set", "VAR=value", NULL};

    int result = set_function(command, 2, NULL);

    cr_assert_eq(result, EXIT_FAILURE, "Expected result to be EXIT_FAILURE for NULL shell context");
}