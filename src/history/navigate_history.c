/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** navigate_history
*/

#include "history.h"

history_record_t *get_previous_history_record(history_record_t *current)
{
    if (current == NULL || current->previous == NULL)
        return current;
    return current->previous;
}

history_record_t *get_next_history_record(history_record_t *current)
{
    if (current == NULL || current->next == NULL)
        return current;
    return current->next;
}
