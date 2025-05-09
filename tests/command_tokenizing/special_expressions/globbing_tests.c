/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for handle_globbings function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "globbings.h"

static void redirect_all_output(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(handle_globbings, no_match_pattern, .init = redirect_all_output)
{
    const char *pattern = "nonexistent_file_*.c";
    const char *command = "ls";
    char **result = handle_globbings(pattern, command, true);

    cr_assert_null(result, "Expected result to be NULL for a pattern with no matches");
}

Test(handle_globbings, no_match_pattern_no_error, .init = redirect_all_output)
{
    const char *pattern = "nonexistent_file_*.c";
    const char *command = "ls";
    char **result = handle_globbings(pattern, command, false);

    cr_assert_null(result, "Expected result to be NULL for a pattern with no matches");
    cr_assert_stdout_eq_str("", "Expected no error message when show_error is false");
}

Test(handle_globbings, invalid_pattern, .init = redirect_all_output)
{
    const char *pattern = "[invalid_pattern";
    const char *command = "ls";
    char **result = handle_globbings(pattern, command, true);

    cr_assert_null(result, "Expected result to be NULL for an invalid pattern");
}

Test(handle_globbings, special_case_dollar_question)
{
    const char *pattern = "$?";
    const char *command = "ls";
    char **result = handle_globbings(pattern, command, true);

    cr_assert_null(result, "Expected result to be NULL for the special case '$?'");
} 
