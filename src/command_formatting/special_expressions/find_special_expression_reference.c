/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** starts with special expression
*/


#include <stddef.h>
#include <string.h>

#include "special_expressions.h"

const special_expr_t *find_special_expression_reference(const char *token)
{
    for (int i = 0; i < NB_SPECIAL_EXPRESSIONS; i++) {
        if (strncmp(special_expressions[i].original_expr, token,
            special_expressions[i].original_expr_len) == 0) {
            return &special_expressions[i];
        }
    }
    return NULL;
}
