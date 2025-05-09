/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_parenthesis_execution function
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

Test(handle_parenthesis_execution, valid_subshell_command)
{
    shell_context_t *context = create_test_shell_context();
    char *formatted_command[] = {"echo", "(ls)", NULL};

    int result = handle_parenthesis_execution(formatted_command, 1, context);

    cr_assert_eq(result, 0, "Expected result to be 0 for valid subshell command");
    free_test_shell_context(context);
}
