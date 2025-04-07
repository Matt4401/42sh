/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get highest priority operator index
*/

#include <stddef.h>

#include "command_formatting.h"
#include "operators.h"

int get_highest_priority_operator_index(char **command)
{
    float highest_priority = LOWEST_PRIORITY;
    int highest_priority_idx = -1;
    const operator_t *operator_ref;

    if (command == NULL)
        return -1;
    for (int i = 0; command[i] != NULL; i++) {
        operator_ref = find_operator_reference(command[i]);
        if (operator_ref != NULL &&
            operator_ref->priority_level < highest_priority) {
            highest_priority = operator_ref->priority_level;
            highest_priority_idx = i;
        }
    }
    return highest_priority_idx;
}
