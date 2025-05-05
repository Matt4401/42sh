/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** alias
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alias.h"

alias_t *create_alias(const char *name, const char *value)
{
    alias_t *new_alias = malloc(sizeof(alias_t));

    if (!new_alias)
        return NULL;
    new_alias->name = strdup(name);
    new_alias->value = strdup(value);
    new_alias->next = NULL;
    return new_alias;
}

void add_alias(alias_t **head, const char *name, const char *value)
{
    alias_t *current = *head;
    alias_t *new_alias = NULL;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            free(current->value);
            current->value = strdup(value);
            return;
        }
        current = current->next;
    }
    new_alias = create_alias(name, value);
    new_alias->next = *head;
    *head = new_alias;
}

void list_aliases(const alias_t *head)
{
    while (head) {
        if (strchr(head->value, ' '))
            printf("%s\t(%s)\n", head->name, head->value);
        else
            printf("%s\t%s\n", head->name, head->value);
        head = head->next;
    }
    fflush(stdout);
}

const char *get_alias_value(const alias_t *head, const char *name)
{
    while (head) {
        if (strcmp(head->name, name) == 0)
            return head->value;
        head = head->next;
    }
    return NULL;
}
