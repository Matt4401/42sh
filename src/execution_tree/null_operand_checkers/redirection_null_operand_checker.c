/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** semicolon null command checker
*/

#include <stdbool.h>
#include <stdio.h>

#include "operators.h"

bool redirection_null_operand_checker(const bool is_left_null,
    const bool is_right_null)
{
    if (is_right_null) {
        fprintf(stderr, NO_REDIRECT_ERROR_MESSAGE);
        return false;
    }
    if (is_left_null) {
        fprintf(stderr, NULL_COMMAND_ERROR_MESSAGE);
        return false;
    }
    return true;
}
