/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get last history record
*/

#include <special_expressions.h>
#include <stddef.h>

#include "env.h"
#include "history.h"
#include "my.h"

char *get_last_command(const shell_context_t *shell_context)
{
    const history_record_t *last_history_record =
        get_last_history_record(shell_context->history);

    return last_history_record == NULL ? NULL :
        my_strdup(last_history_record->line);
}
