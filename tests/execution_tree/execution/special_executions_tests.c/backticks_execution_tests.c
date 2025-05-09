/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_backticks_execution and related functions
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "execution_tree.h"
#include "shell_context.h"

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
    free(context->env);
    free(context);
}

Test(substitute_backticks_with_output, empty_backticks, .init = cr_redirect_stderr)
{
    shell_context_t *context = create_test_shell_context();
    const char *arg = "echo ``";

    char *result = substitute_backticks_with_output(arg, context);

    cr_assert_null(result, "Expected result to be NULL for empty backticks");
    cr_assert_stderr_eq_str(": Command not found.\n", "Expected error message for empty backticks");

    free_test_shell_context(context);
}

Test(substitute_backticks_with_output, invalid_command, .init = cr_redirect_stderr)
{
    shell_context_t *context = create_test_shell_context();
    const char *arg = "echo `invalid_command`";

    char *result = substitute_backticks_with_output(arg, context);

    cr_assert_null(result, "Expected result to be NULL for invalid command");
    cr_assert_stderr_eq_str(": Command not found.\n", "Expected error message for invalid command");

    free_test_shell_context(context);
}

Test(substitute_backticks_with_output, no_backticks)
{
    shell_context_t *context = create_test_shell_context();
    const char *arg = "echo hello";

    char *result = substitute_backticks_with_output(arg, context);

    cr_assert_not_null(result, "Expected result to not be NULL for argument without backticks");
    cr_assert_str_eq(result, arg, "Expected result to be the same as the original argument");

    free(result);
    free_test_shell_context(context);
}
