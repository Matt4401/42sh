/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** tokenized_operators
*/

#include "command_tokenizing.h"

int handle_operators(command_token_t *command_token,
    const char *command, int *idx, const bool accept_operator)
{
    const operator_t *operator_ref =
        find_operator_reference(command + *idx);

    if (operator_ref == NULL)
        return 1;
    if (accept_operator) {
        if (!concatenate_with_final_token(&command_token->token,
            command + *idx, operator_ref->len))
            return -1;
        *idx += operator_ref->len;
    }
    return 0;
}
