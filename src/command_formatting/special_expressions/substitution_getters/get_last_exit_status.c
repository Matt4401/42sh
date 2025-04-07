/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get last exit status
*/

#include <stddef.h>

#include "env.h"
#include "history.h"
#include "my.h"
#include "special_expressions.h"

char *get_last_exit_status(const shell_context_t *shell_context)
{
    const history_record_t *last_history_record =
        get_last_history_record(shell_context->history);

    return my_itoa(last_history_record == NULL ? 0 :
        last_history_record->exit_status);
}
