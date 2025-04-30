/*
** EPITECH PROJECT, 2025
** B-PSU-200-NAN-2-1-42sh-thomas.boucard
** File description:
** add_variable_in_list
*/

#include <stdlib.h>
#include <string.h>

#include "env.h"

local_variable_t *create_var(const char *name, const char *value)
{
    local_variable_t *var = malloc(sizeof(local_variable_t));

    if (!var)
        return NULL;
    var->name = strdup(name);
    var->value = value ? strdup(value) : NULL;
    var->next = NULL;
    return var;
}

void add_intern_var(local_variable_t **head, const char *name,
    const char *value)
{
    local_variable_t *new_var = create_var(name, value);
    local_variable_t *temp = NULL;

    if (!new_var)
        return;
    if (*head == NULL) {
        *head = new_var;
        return;
    }
    temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = new_var;
}
