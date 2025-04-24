/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** intolerant null operand checker
*/

#include <stdbool.h>
#include <stdio.h>

#include "operators.h"

bool intolerant_null_operand_checker(const bool is_left_null,
    const bool is_right_null)
{
    if (is_left_null || is_right_null) {
        fprintf(stderr, NULL_COMMAND_ERROR_MESSAGE);
        return false;
    }
    return true;
}
