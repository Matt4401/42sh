/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** Tests for extract_name and extract_value functions
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include "env.h"

Test(extract_name, valid_argument_with_value)
{
    const char *arg = "VAR=value";
    char *name = extract_name(arg);

    cr_assert_not_null(name, "Expected name to not be NULL");
    cr_assert_str_eq(name, "VAR", "Expected name to be 'VAR', got '%s'", name);

    free(name);
}

Test(extract_name, valid_argument_without_value)
{
    const char *arg = "VAR";
    char *name = extract_name(arg);

    cr_assert_not_null(name, "Expected name to not be NULL");
    cr_assert_str_eq(name, "VAR", "Expected name to be 'VAR', got '%s'", name);

    free(name);
}

Test(extract_name, empty_argument)
{
    const char *arg = "";
    char *name = extract_name(arg);

    cr_assert_not_null(name, "Expected name to not be NULL for empty argument");
    cr_assert_str_eq(name, "", "Expected name to be an empty string, got '%s'", name);

    free(name);
}

Test(extract_value, valid_argument_with_value)
{
    const char *arg = "VAR=value";
    char *value = extract_value(arg);

    cr_assert_not_null(value, "Expected value to not be NULL");
    cr_assert_str_eq(value, "value", "Expected value to be 'value', got '%s'", value);

    free(value);
}

Test(extract_value, valid_argument_without_value)
{
    const char *arg = "VAR";
    char *value = extract_value(arg);

    cr_assert_null(value, "Expected value to be NULL for argument without '='");
}

Test(extract_value, empty_argument)
{
    const char *arg = "";
    char *value = extract_value(arg);

    cr_assert_null(value, "Expected value to be NULL for empty argument");
}

Test(extract_name, argument_with_multiple_equals)
{
    const char *arg = "VAR=value=extra";
    char *name = extract_name(arg);

    cr_assert_not_null(name, "Expected name to not be NULL");
    cr_assert_str_eq(name, "VAR", "Expected name to be 'VAR', got '%s'", name);

    free(name);
}

Test(extract_value, argument_with_multiple_equals)
{
    const char *arg = "VAR=value=extra";
    char *value = extract_value(arg);

    cr_assert_not_null(value, "Expected value to not be NULL");
    cr_assert_str_eq(value, "value=extra", "Expected value to be 'value=extra', got '%s'", value);

    free(value);
}