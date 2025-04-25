/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** tests count_command_tokens
*/

#include <stdio.h>
#include <criterion/criterion.h>

#include "command_tokenizing.h"

Test(count_command_tokens, valid_cases) {
    cr_assert_eq(count_command_tokens("ls -l"), 2);
    cr_assert_eq(count_command_tokens("ls -l | grep tty"), 5);
    cr_assert_eq(count_command_tokens("ls -l|grep tty"), 5);
    cr_assert_eq(count_command_tokens("ls -l |grep tty| wc -l"), 8);
}

Test(count_command_tokens, edge_cases) {
    cr_assert_eq(count_command_tokens(""), 0);
    cr_assert_eq(count_command_tokens(" "), 0);
    cr_assert_eq(count_command_tokens("|"), 1);
    cr_assert_eq(count_command_tokens("||"), 2);
    cr_assert_eq(count_command_tokens(" ls "), 1);
}

Test(count_command_tokens, complex_cases) {
    cr_assert_eq(count_command_tokens("cat file.txt | grep 'pattern' | wc -l"), 8);
    cr_assert_eq(count_command_tokens("find . -type f -name '*.c' | xargs grep 'main'"), 10);
}
