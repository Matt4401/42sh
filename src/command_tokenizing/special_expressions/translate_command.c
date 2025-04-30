/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** translate command
*/

#include <stdbool.h>

#include "command_tokenizing.h"

bool translate_command(command_token_t **command,
    const shell_context_t *shell_context)
{
    const special_expr_t *special_expr_idx;

    for (int i = 0; command[i] != NULL; i++) {
        special_expr_idx =
            find_special_expression_reference(command[i]->token);
        if (special_expr_idx == NULL)
            continue;
        if (substitute_special_expression(&command[i]->token, special_expr_idx,
            shell_context) == false) {
            return false;
        }
    }
    return true;
}
