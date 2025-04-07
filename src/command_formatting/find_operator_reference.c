/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** starts with operator
*/

#include <stddef.h>

#include "my.h"
#include "operators.h"

const operator_t *find_operator_reference(const char *str)
{
    for (int i = 0; i < NB_OPERATORS; i++) {
        if (my_strncmp(operators[i].operator, str, operators[i].len) == 0) {
            return &operators[i];
        }
    }
    return NULL;
}
