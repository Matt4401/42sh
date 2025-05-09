/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_backticks function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "command_tokenizing.h"

static command_token_t *create_test_command_token(void)
{
    command_token_t *token = malloc(sizeof(command_token_t));
    if (!token)
        return NULL;

    token->token = NULL;
    token->nb_intervals = 0;
    token->inhibitor_intervals = NULL;

    return token;
}

static void free_test_command_token(command_token_t *token)
{
    if (token->token)
        free(token->token);
    free(token);
}

Test(handle_backticks, valid_backticks, .init = cr_redirect_stderr)
{
    const char *command = "echo `ls`";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_backticks(next_token, command, &idx, &token_len);

    cr_assert_eq(result, 0, "Expected result to be 0 for valid backticks");
    cr_assert_str_eq(next_token->token, "`ls`", "Expected token to be '`ls`', got '%s'", next_token->token);
    cr_assert_eq(idx, 9, "Expected idx to be 9 after parsing, got %d", idx);
    cr_assert_eq(token_len, 4, "Expected token_len to be 4, got %d", token_len);

    free_test_command_token(next_token);
}

Test(handle_backticks, unmatched_backticks, .init = cr_redirect_stderr)
{
    const char *command = "echo `ls";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_backticks(next_token, command, &idx, &token_len);

    cr_assert_eq(result, -1, "Expected result to be -1 for unmatched backticks");
    cr_assert_stderr_eq_str("Unmatched '`'.\n", "Expected error message for unmatched backticks");
    cr_assert_null(next_token->token, "Expected token to remain NULL for unmatched backticks");

    free_test_command_token(next_token);
}

Test(handle_backticks, empty_backticks, .init = cr_redirect_stderr)
{
    const char *command = "echo ``";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_backticks(next_token, command, &idx, &token_len);

    cr_assert_eq(result, 0, "Expected result to be 0 for empty backticks");
    cr_assert_str_eq(next_token->token, "``", "Expected token to be '``', got '%s'", next_token->token);
    cr_assert_eq(idx, 7, "Expected idx to be 7 after parsing, got %d", idx);
    cr_assert_eq(token_len, 2, "Expected token_len to be 2, got %d", token_len);

    free_test_command_token(next_token);
}

Test(handle_backticks, no_backticks_at_index, .init = cr_redirect_stderr)
{
    const char *command = "echo ls";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_backticks(next_token, command, &idx, &token_len);

    cr_assert_eq(result, -1, "Expected result to be -1 for no backticks at index");
    cr_assert_null(next_token->token, "Expected token to remain NULL for no backticks at index");

    free_test_command_token(next_token);
}