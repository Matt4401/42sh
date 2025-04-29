/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** get next inhibitor idx
*/

#include "command_tokenizing.h"

int get_next_inhibitor_idx(const char *command, const int len)
{
    const inhibitor_t *inhibitor_ref;

    for (int i = 0; command[i] != '\0' && i < len; i++) {
        inhibitor_ref = find_opening_inhibitor_reference(command + i);
        if (inhibitor_ref != NULL)
            return i;
    }
    return -1;
}
