/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for substitute_special_expression function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "special_expressions.h"
#include "shell_context.h"
#include "command_tokenizing.h"

static shell_context_t *create_test_shell_context(void)
{
    shell_context_t *context = malloc(sizeof(shell_context_t));
    if (!context)
        return NULL;

    context->env = NULL;
    context->history = NULL;
    context->last_exit_status = 42;

    return context;
}

static void free_test_shell_context(shell_context_t *context)
{
    free(context);
}

Test(substitute_special_expression, valid_substitution)
{
    shell_context_t *context = create_test_shell_context();
    char *token = strdup("echo $?");

    special_expr_t special_expr = {
        "$?",
        2,
        get_last_exit_status,
        "Error: Unable to substitute $?\n"
    };

    bool result = substitute_special_expression(&token, &special_expr, context);

    cr_assert(result, "Expected substitution to succeed");
    cr_assert_str_eq(token, "42ho $?", "Expected token to be substituted with '42ho $', got '%s'", token);

    free(token);
    free_test_shell_context(context);
}

Test(substitute_special_expression, substitution_with_suffix)
{
    shell_context_t *context = create_test_shell_context();
    char *token = strdup("$? and more");

    special_expr_t special_expr = {
        "$?",
        2,
        get_last_exit_status,
        "Error: Unable to substitute $?\n"
    };

    bool result = substitute_special_expression(&token, &special_expr, context);

    cr_assert(result, "Expected substitution to succeed");
    cr_assert_str_eq(token, "42 and more", "Expected token to be substituted with '42 and more', got '%s'", token);

    free(token);
    free_test_shell_context(context);
}
