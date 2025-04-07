/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** test get built-in reference
*/

#include <criterion/criterion.h>

#include "builtin_commands.h"

Test(get_builtin_reference, valid_cases)
{
    cr_assert_eq(get_builtin_reference("cd"), &builtin_commands[0]);
    cr_assert_eq(get_builtin_reference("env"), &builtin_commands[1]);
    cr_assert_eq(get_builtin_reference("setenv"), &builtin_commands[2]);
    cr_assert_eq(get_builtin_reference("unsetenv"), &builtin_commands[3]);
    cr_assert_eq(get_builtin_reference("history"), &builtin_commands[4]);
}

Test(get_builtin_reference, invalid_cases)
{
    cr_assert_null(get_builtin_reference("Cd"));
    cr_assert_null(get_builtin_reference("setenvironment"));
    cr_assert_null(get_builtin_reference("ls"));
}

Test(get_builtin_reference, edge_cases)
{
    cr_assert_null(get_builtin_reference(""));
    cr_assert_null(get_builtin_reference(" "));
}
