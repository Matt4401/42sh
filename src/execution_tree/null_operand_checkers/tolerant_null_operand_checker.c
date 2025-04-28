/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** intolerant null operand checker
*/

#include <stdbool.h>

/*
The reason for having a function that only returns true is for the checking of
null command around the semicolon operator as one function is needed for each
of the operators, even those who don't mind not having any operands.
*/

bool tolerant_null_operand_checker([[maybe_unused]] bool is_left_null,
    [[maybe_unused]] bool is_right_null)
{
    return true;
}
