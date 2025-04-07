/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** translate command
*/

#include <stdbool.h>
#include <stddef.h>

#include "command_formatting.h"
#include "history.h"

bool translate_command(char **command, const shell_context_t *shell_context)
{
    const special_expr_t *special_expr_idx;

    for (int i = 0; command[i] != NULL; i++) {
        special_expr_idx = find_special_expression_reference(command[i]);
        if (special_expr_idx == NULL)
            continue;
        if (substitute_special_expression(&command[i], special_expr_idx,
            shell_context) == false) {
            return false;
        }
    }
    return true;
}
