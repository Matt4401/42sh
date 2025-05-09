/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for substitute_globbings_in_args function
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <string.h>
#include "globbings.h"

static void redirect_all_output(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(substitute_globbings_in_args, null_args)
{
    char **result = substitute_globbings_in_args(NULL, true);

    cr_assert_null(result, "Expected result to be NULL for NULL args");
}

Test(substitute_globbings_in_args, empty_args)
{
    char *args[] = {NULL};
    char **result = substitute_globbings_in_args(args, true);

    cr_assert_not_null(result, "Expected result to not be NULL for empty args");
    cr_assert_null(result[0], "Expected result to be NULL-terminated for empty args");

    free(result);
}