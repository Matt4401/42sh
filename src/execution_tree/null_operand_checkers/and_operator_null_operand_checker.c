/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** and operator null operand checker
*/

#include <stdbool.h>
#include <stdio.h>

#include "operators.h"

bool and_operator_null_operand_checker(const bool is_left_null,
    const bool is_right_null)
{
    if (is_right_null && !is_left_null) {
        fprintf(stderr, NULL_COMMAND_ERROR_MESSAGE);
        return false;
    }
    return true;
}
