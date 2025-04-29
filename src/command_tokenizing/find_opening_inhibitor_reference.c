/*
** EPITECH PROJECT, 2025
** minishell2
** File description:
** find opening inhibitor reference
*/

#include <string.h>

#include "command_tokenizing.h"

const inhibitor_t *find_opening_inhibitor_reference(const char *str)
{
    for (int i = 0; i < NB_INHIBITORS; i++) {
        if (strncmp(inhibitors[i].opening_str, str, inhibitors[i].len) == 0) {
            return &inhibitors[i];
        }
    }
    return NULL;
}
