/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** free_variables
*/

#include <stdlib.h>

#include "env.h"

void free_locals_variables(local_variable_t *local_var)
{
    if (local_var == NULL)
        return;
    if (local_var->next != NULL)
        free_locals_variables(local_var->next);
    free(local_var->name);
    free(local_var->value);
    free(local_var);
}
