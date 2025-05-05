/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** tests find_operator_reference
*/

#include <stdio.h>
#include <criterion/criterion.h>

#include "command_tokenizing.h"

Test(find_operator_reference, valid_cases) {
    cr_assert_eq(find_operator_reference(";test")->id, SEMICOLON);
    cr_assert_eq(find_operator_reference("||test")->id, OR);
    cr_assert_eq(find_operator_reference("&&test")->id, AND);
    cr_assert_eq(find_operator_reference("|test")->id, PIPE);
    cr_assert_eq(find_operator_reference(">>test")->id, DOUBLE_RIGHT_REDIRECTION);
    cr_assert_eq(find_operator_reference(">test")->id, SINGLE_RIGHT_REDIRECTION);
    cr_assert_eq(find_operator_reference("<<test")->id, DOUBLE_LEFT_REDIRECTION);
    cr_assert_eq(find_operator_reference("<test")->id, SINGLE_LEFT_REDIRECTION);

}

Test(find_operator_reference, invalid_cases) {
    cr_assert_eq(find_operator_reference("test;"), NULL);
    cr_assert_eq(find_operator_reference("test|"), NULL);
    cr_assert_eq(find_operator_reference("test>>"), NULL);
    cr_assert_eq(find_operator_reference("test>"), NULL);
    cr_assert_eq(find_operator_reference("test<<"), NULL);
    cr_assert_eq(find_operator_reference("test<"), NULL);
}

Test(find_operator_reference, edge_cases) {
    cr_assert_eq(find_operator_reference(""), NULL);
    cr_assert_eq(find_operator_reference(" "), NULL);
}
