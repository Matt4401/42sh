/*
** EPITECH PROJECT, 2025
** 42sh
** File description:
** unalias_builtin
*/

#include <stdio.h>
#include <string.h>
#include "alias.h"
#include "shell_context.h"

#include <stdio.h>
#include <string.h>
#include "alias.h"
#include "shell_context.h"

int unalias_builtin(char **command, int nb_args,
    shell_context_t *shell_context)
{
    size_t len;
    char *alias_name;

    if (nb_args < 2) {
        fprintf(stderr, "unalias: usage: unalias name [name ...]\n");
        return 1;
    }
    for (int i = 1; i < nb_args; i++) {
        alias_name = command[i];
        len = strlen(alias_name);
        if (len >= 2 && alias_name[0] == '"' && alias_name[len - 1] == '"') {
            alias_name[len - 1] = '\0';
            alias_name++;
        }
        remove_alias(&shell_context->alias_list, alias_name);
    }
    return 0;
}
