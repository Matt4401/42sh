/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for unset_function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "env.h"
#include "shell_context.h"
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

static void add_local_variable(environment_t *env, const char *name, const char *value)
{
    local_variable_t *new_var = malloc(sizeof(local_variable_t));
    new_var->name = strdup(name);
    new_var->value = value ? strdup(value) : NULL;
    new_var->next = env->local_variables;
    env->local_variables = new_var;
}

Test(unset_function, remove_existing_variable)
{
    shell_context_t *context = create_test_shell_context();
    add_local_variable(context->env, "VAR1", "value1");
    add_local_variable(context->env, "VAR2", "value2");

    char *command[] = {"unset", "VAR1", NULL};
    int result = unset_function(command, 2, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for successful unset");
    cr_assert_null(context->env->local_variables->next, "Expected only one variable to remain");
    cr_assert_str_eq(context->env->local_variables->name, "VAR2", "Expected remaining variable to be 'VAR2'");

    free_test_shell_context(context);
}

Test(unset_function, remove_nonexistent_variable)
{
    shell_context_t *context = create_test_shell_context();
    add_local_variable(context->env, "VAR1", "value1");

    char *command[] = {"unset", "VAR2", NULL};
    int result = unset_function(command, 2, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for non-existent variable");
    cr_assert_not_null(context->env->local_variables, "Expected existing variable to remain");
    cr_assert_str_eq(context->env->local_variables->name, "VAR1", "Expected remaining variable to be 'VAR1'");

    free_test_shell_context(context);
}

Test(unset_function, too_few_arguments, .init = cr_redirect_stderr)
{
    shell_context_t *context = create_test_shell_context();

    char *command[] = {"unset", NULL};
    int result = unset_function(command, 1, context);

    cr_assert_eq(result, EXIT_FAILURE, "Expected result to be EXIT_FAILURE for too few arguments");
    cr_assert_stderr_eq_str("unset: Too few arguments.\n", "Expected error message for too few arguments");

    free_test_shell_context(context);
}

Test(unset_function, null_shell_context)
{
    char *command[] = {"unset", "VAR1", NULL};
    int result = unset_function(command, 2, NULL);

    cr_assert_eq(result, EXIT_FAILURE, "Expected result to be EXIT_FAILURE for NULL shell context");
}

Test(unset_function, remove_multiple_variables)
{
    shell_context_t *context = create_test_shell_context();
    add_local_variable(context->env, "VAR1", "value1");
    add_local_variable(context->env, "VAR2", "value2");
    add_local_variable(context->env, "VAR3", "value3");

    char *command[] = {"unset", "VAR1", "VAR3", NULL};
    int result = unset_function(command, 3, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for successful unset of multiple variables");
    cr_assert_not_null(context->env->local_variables, "Expected one variable to remain");
    cr_assert_str_eq(context->env->local_variables->name, "VAR2", "Expected remaining variable to be 'VAR2'");

    free_test_shell_context(context);
}
