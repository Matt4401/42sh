/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** supstitute special expression
*/

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shell_context.h"
#include "special_expressions.h"

bool substitute_special_expression(char **og_token,
    const special_expr_t *special_expression,
    const shell_context_t *shell_context)
{
    const char *substitution =
        special_expression->substitution_getter(shell_context);
    char *new_token;
    char *og_token_cpy = strdup(*og_token);

    if (substitution == NULL) {
        printf("%s", special_expression->error_message);
        return false;
    }
    new_token = malloc(sizeof(char) * (strlen(*og_token) + strlen(
        substitution) - special_expression->original_expr_len + 1));
    if (new_token == NULL || og_token_cpy == NULL)
        return false;
    strcpy(new_token, substitution);
    strcat(new_token, og_token_cpy + special_expression->original_expr_len);
    free(*og_token);
    free(og_token_cpy);
    *og_token = new_token;
    return true;
}
