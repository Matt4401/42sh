/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get last exit status
*/

#include <stdio.h>

#include "history.h"
#include "special_expressions.h"

char *get_last_exit_status(const shell_context_t *shell_context)
{
    static char buffer[MAX_INT_LEN];

    snprintf(buffer, sizeof(buffer), "%d", shell_context->last_exit_status);
    return buffer;
}
