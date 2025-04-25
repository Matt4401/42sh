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
    cr_assert_eq(find_operator_reference(";test"), &operators[0]);
    cr_assert_eq(find_operator_reference("&&test"), &operators[1]);
    cr_assert_eq(find_operator_reference("||test"), &operators[2]);
    cr_assert_eq(find_operator_reference("|test"), &operators[3]);
    cr_assert_eq(find_operator_reference(">>test"), &operators[4]);
    cr_assert_eq(find_operator_reference(">test"), &operators[5]);
    cr_assert_eq(find_operator_reference("<<test"), &operators[6]);
    cr_assert_eq(find_operator_reference("<test"), &operators[7]);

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
