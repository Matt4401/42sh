/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** starts with operator
*/

#include <stddef.h>
#include <string.h>

#include "operators.h"

#include <stdio.h>
const operator_t *find_operator_reference(const char *str)
{
    for (int i = 0; i < NB_OPERATORS; i++) {
        if (strncmp(operators[i].operator, str, operators[i].len) == 0) {
            return &operators[i];
        }
    }
    return NULL;
}
