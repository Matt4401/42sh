/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** supstitute special expression
*/

#include <stdbool.h>
#include <stdlib.h>

#include "my.h"
#include "shell_context.h"
#include "special_expressions.h"

bool substitute_special_expression(char **og_token,
    const special_expr_t *special_expression,
    const shell_context_t *shell_context)
{
    const char *substitution =
        special_expression->substitution_getter(shell_context);
    char *new_token;
    char *og_token_cpy = my_strdup(*og_token);

    if (substitution == NULL) {
        mini_printf("%s", special_expression->error_message);
        return false;
    }
    new_token = malloc(sizeof(char) * (my_strlen(*og_token) + my_strlen(
        substitution) - special_expression->original_expr_len + 1));
    if (new_token == NULL || og_token_cpy == NULL)
        return false;
    my_strcpy(new_token, substitution);
    my_strcat(new_token, og_token_cpy + special_expression->original_expr_len);
    free(*og_token);
    free(og_token_cpy);
    *og_token = new_token;
    return true;
}
