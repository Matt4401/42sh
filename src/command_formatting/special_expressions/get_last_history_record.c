/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get last history record
*/

#include <stddef.h>

#include "history.h"

history_record_t *get_last_history_record(const history_t *history)
{
    if (history == NULL || history->records == NULL)
        return NULL;
    return *history->records;
}
