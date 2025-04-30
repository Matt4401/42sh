/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get highest priority operator index
*/

#include "command_tokenizing.h"
#include "operators.h"

int get_highest_priority_operator_index(command_token_node_t **command)
{
    float highest_priority = LOWEST_PRIORITY;
    int highest_priority_idx = -1;
    int index = 0;
    const operator_t *operator_ref;
    const command_token_node_t *current = *command;

    while (current != NULL) {
        operator_ref = find_operator_reference(current->command_token->token);
        if (operator_ref != NULL &&
            operator_ref->priority_level < highest_priority) {
            highest_priority = operator_ref->priority_level;
            highest_priority_idx = index;
        }
        index++;
        current = current->next;
    }
    return highest_priority_idx;
}
