/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** add inhibitor interval
*/

#include <stdlib.h>

#include "command_tokenizing.h"

bool add_inhibitor_interval(command_token_t *command_token,
    const inhibitor_type_t inhibitor_type, const int opening_idx,
    const int closing_idx)
{
    inhibitor_interval_t *tmp;

    command_token->nb_intervals++;
    tmp = realloc(command_token->inhibitor_intervals,
        sizeof(inhibitor_interval_t) * (command_token->nb_intervals + 1));
    if (tmp == NULL)
        return false;
    command_token->inhibitor_intervals = tmp;
    command_token->inhibitor_intervals[command_token->nb_intervals - 1].
        inhibitor_type = inhibitor_type;
    command_token->inhibitor_intervals[command_token->nb_intervals - 1].
        opening_idx = opening_idx;
    command_token->inhibitor_intervals[command_token->nb_intervals - 1].
        closing_idx = closing_idx;
    return true;
}
