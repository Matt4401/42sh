/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_inhibitors function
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
    free(token->inhibitor_intervals);
    free(token);
}

Test(handle_inhibitors, valid_single_quotes, .init = cr_redirect_stderr)
{
    const char *command = "echo 'hello world'";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_inhibitors(next_token, command, &idx, &token_len);

    cr_assert_eq(result, 0, "Expected result to be 0 for valid single quotes");
    cr_assert_str_eq(next_token->token, "hello world", "Expected token to be 'hello world', got '%s'", next_token->token);
    cr_assert_eq(idx, 18, "Expected idx to be 18 after parsing, got %d", idx);
    cr_assert_eq(token_len, 11, "Expected token_len to be 11, got %d", token_len);

    free_test_command_token(next_token);
}

Test(handle_inhibitors, valid_double_quotes, .init = cr_redirect_stderr)
{
    const char *command = "echo \"hello world\"";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_inhibitors(next_token, command, &idx, &token_len);

    cr_assert_eq(result, 0, "Expected result to be 0 for valid double quotes");
    cr_assert_str_eq(next_token->token, "hello world", "Expected token to be 'hello world', got '%s'", next_token->token);
    cr_assert_eq(idx, 18, "Expected idx to be 18 after parsing, got %d", idx);
    cr_assert_eq(token_len, 11, "Expected token_len to be 11, got %d", token_len);

    free_test_command_token(next_token);
}

Test(handle_inhibitors, no_inhibitors, .init = cr_redirect_stderr)
{
    const char *command = "echo hello";
    int idx = 5;
    int token_len = 0;
    command_token_t *next_token = create_test_command_token();

    int result = handle_inhibitors(next_token, command, &idx, &token_len);

    cr_assert_eq(result, 1, "Expected result to be 1 for no inhibitors");
    cr_assert_null(next_token->token, "Expected token to remain NULL for no inhibitors");

    free_test_command_token(next_token);
}
