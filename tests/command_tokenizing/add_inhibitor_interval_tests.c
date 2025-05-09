/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for add_inhibitor_interval function
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <stdbool.h>
#include "command_tokenizing.h"

static command_token_t *create_test_command_token(void)
{
    command_token_t *command_token = malloc(sizeof(command_token_t));
    if (!command_token)
        return NULL;
    command_token->nb_intervals = 0;
    command_token->inhibitor_intervals = NULL;
    return command_token;
}

static void free_test_command_token(command_token_t *command_token)
{
    free(command_token->inhibitor_intervals);
    free(command_token);
}

Test(add_inhibitor_interval, add_single_interval)
{
    command_token_t *command_token = create_test_command_token();
    cr_assert_not_null(command_token, "Failed to allocate command_token");

    bool result = add_inhibitor_interval(command_token, SINGLE_QUOTE, 5, 10);

    cr_assert(result, "Expected add_inhibitor_interval to return true");
    cr_assert_eq(command_token->nb_intervals, 1, "Expected 1 interval, got %d", command_token->nb_intervals);
    cr_assert_eq(command_token->inhibitor_intervals[0].inhibitor_type, SINGLE_QUOTE, "Expected inhibitor type SINGLE_QUOTE");
    cr_assert_eq(command_token->inhibitor_intervals[0].opening_idx, 5, "Expected opening_idx to be 5");
    cr_assert_eq(command_token->inhibitor_intervals[0].closing_idx, 10, "Expected closing_idx to be 10");

    free_test_command_token(command_token);
}

Test(add_inhibitor_interval, add_multiple_intervals)
{
    command_token_t *command_token = create_test_command_token();
    cr_assert_not_null(command_token, "Failed to allocate command_token");

    bool result1 = add_inhibitor_interval(command_token, SINGLE_QUOTE, 5, 10);
    bool result2 = add_inhibitor_interval(command_token, DOUBLE_QUOTE, 15, 20);

    cr_assert(result1, "Expected first add_inhibitor_interval to return true");
    cr_assert(result2, "Expected second add_inhibitor_interval to return true");
    cr_assert_eq(command_token->nb_intervals, 2, "Expected 2 intervals, got %d", command_token->nb_intervals);

    cr_assert_eq(command_token->inhibitor_intervals[0].inhibitor_type, SINGLE_QUOTE, "Expected first inhibitor type SINGLE_QUOTE");
    cr_assert_eq(command_token->inhibitor_intervals[0].opening_idx, 5, "Expected first opening_idx to be 5");
    cr_assert_eq(command_token->inhibitor_intervals[0].closing_idx, 10, "Expected first closing_idx to be 10");

    cr_assert_eq(command_token->inhibitor_intervals[1].inhibitor_type, DOUBLE_QUOTE, "Expected second inhibitor type DOUBLE_QUOTE");
    cr_assert_eq(command_token->inhibitor_intervals[1].opening_idx, 15, "Expected second opening_idx to be 15");
    cr_assert_eq(command_token->inhibitor_intervals[1].closing_idx, 20, "Expected second closing_idx to be 20");

    free_test_command_token(command_token);
}
