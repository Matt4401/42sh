/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** unalias
*/
#include <stdlib.h>
#include <string.h>

#include "alias.h"

static void free_alias_node(alias_t **head, alias_t *current, alias_t *prev)
{
    if (prev)
        prev->next = current->next;
    else
        *head = current->next;
    free(current->name);
    free(current->value);
    free(current);
}

void remove_alias(alias_t **head, const char *name)
{
    alias_t *current = *head;
    alias_t *prev = NULL;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            free_alias_node(head, current, prev);
            return;
        }
        prev = current;
        current = current->next;
    }
}
