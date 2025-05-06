/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** unalias_builtin
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alias.h"
#include "shell_context.h"

static char *sanitize_alias_name(const char *alias_name)
{
    size_t len = strlen(alias_name);
    char *alias_buffer = malloc(len + 1);

    if (!alias_buffer)
        return NULL;
    strncpy(alias_buffer, alias_name, len);
    alias_buffer[len] = '\0';
    if (len >= 2 && alias_buffer[0] == '"' && alias_buffer[len - 1] == '"') {
        alias_buffer[len - 1] = '\0';
        return alias_buffer + 1;
    }
    return alias_buffer;
}

int unalias_builtin(char **command, int nb_args,
    shell_context_t *shell_context)
{
    char *alias_name;

    if (nb_args < 2) {
        fprintf(stderr, "unalias: usage: unalias name [name ...]\n");
        return 1;
    }
    for (int i = 1; i < nb_args; i++) {
        alias_name = sanitize_alias_name(command[i]);
        if (!alias_name) {
            fprintf(stderr, "unalias: memory allocation error\n");
            return 1;
        }
        remove_alias(&shell_context->alias_list, alias_name);
        free(alias_name);
    }
    return 0;
}
